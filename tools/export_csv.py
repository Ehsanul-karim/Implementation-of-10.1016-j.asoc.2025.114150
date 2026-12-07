"""
export_csv.py - export the clean workbooks to CSV files for the C++ loader.

Input : UCSP_GA_RG_HH-master/data/small_new_Clean/*.xlsx   (made by clean_data.py)
        UCSP_GA_RG_HH-master/data/large_new_clean/*.xlsx
Output: UCSP Solve/data/small_new_clean/<file>/<sheet>.csv
        UCSP Solve/data/large_new_clean/<file>/<sheet>.csv
        UCSP Solve/data/classrooms.csv

Run:    python export_csv.py
"""
import csv
from pathlib import Path

import openpyxl

TOOLS = Path(__file__).resolve().parent             # .../Implementation Project/UCSP Solve/tools
SRC = TOOLS.parents[2] / "UCSP_GA_RG_HH-master" / "data"
OUT = TOOLS.parent / "data"                          # .../Implementation Project/UCSP Solve/data


def write_sheet(ws, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, lineterminator="\n")
        for row in ws.iter_rows(values_only=True):
            writer.writerow(row)


for src_name, out_name in [("small_new_Clean", "small_new_clean"), ("large_new_clean", "large_new_clean")]:
    for xlsx in sorted((SRC / src_name).glob("*.xlsx")):
        if xlsx.stem == "classrooms":
            continue
        wb = openpyxl.load_workbook(xlsx, read_only=True)
        for ws in wb.worksheets:
            write_sheet(ws, OUT / out_name / xlsx.stem / (ws.title + ".csv"))
        print("exported", out_name + "/" + xlsx.stem, wb.sheetnames)
        wb.close()

wb = openpyxl.load_workbook(SRC / "large_new_clean" / "classrooms.xlsx", read_only=True)
write_sheet(wb["CR"], OUT / "classrooms.csv")
wb.close()
print("exported classrooms.csv")
