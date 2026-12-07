"""
check_objective.py - score the C++ timetables with the authors' own Python objective
and compare with the C++ Evaluator.

Input : <results>/cpp_objective.csv       written by TimetableWriter (C++ scores)
        <results>/<timetable>.csv         one timetable per row group in cpp_objective.csv
Uses  : UCSP_GA_RG_HH-master/obj_function.py  (obj_func_all, obj_func_detail - not changed)
        UCSP_GA_RG_HH-master/data/small_new_Clean, large_new_clean  (the clean workbooks)

For every timetable, every college:
  - rebuild the authors' structures: schedule = 384 x 25 grid of dicts
    {'course', 'class', 'teacher', 'time'}, tr = {teacher name: set of slots}
  - call obj_func_all (F of the college) and obj_func_detail (7 normalised + 7 raw terms)
Then compare college F, every term, the timetable F and the averaged detail with C++.
Pass = every value agrees to 4 decimals.

Run:    python check_objective.py [results folder]       (default: ../results/day3)
"""
import csv
import sys
from pathlib import Path

import numpy as np

TOOLS = Path(__file__).resolve().parent             # .../Implementation Project/UCSP Solve/tools
REPO = TOOLS.parents[2] / "UCSP_GA_RG_HH-master"
SMALL = REPO / "data" / "small_new_Clean"
LARGE = REPO / "data" / "large_new_clean"
TOLERANCE = 0.5e-4                                   # "agree to 4 decimals"

sys.path.insert(0, str(REPO))
import data_loader                                   # noqa: E402  (authors' code)
import obj_function                                  # noqa: E402

# obj_func_all reads the workbook again on every call. Reading only, so a cache gives the
# same data and makes the check minutes faster. The objective functions themselves are untouched.
_cache = {}


def data1_cached(path):
    if path not in _cache:
        _cache[path] = data_loader.data1(path)
    return _cache[path]


obj_function.data1 = data1_cached


def workbook(file_name):
    folder = SMALL if file_name.startswith("l_data") else LARGE
    return str(folder / (file_name + ".xlsx"))


def read_cpp_scores(path):
    """{timetable: {"colleges": [row, ...], "all": row}} from cpp_objective.csv"""
    scores = {}
    with open(path, newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            entry = scores.setdefault(row["timetable"], {"colleges": [], "all": None})
            if row["college"] == "all":
                entry["all"] = row
            else:
                entry["colleges"].append(row)
    return scores


def read_timetable(path):
    with open(path, newline="", encoding="utf-8") as f:
        return [row for row in csv.DictReader(f)]


def python_scores(blocks, file_names, room_names):
    """Score each college with the authors' functions. Returns [(F, nor, ori), ...]."""
    rooms_used = len({int(b["room"]) for b in blocks})    # c_classrooms(schedule_all): all colleges
    num_files = len(file_names)
    result = []
    for f, file_name in enumerate(file_names):
        path = workbook(file_name)
        courses_task, teachers, classes, courses = data1_cached(path)
        task_by_id = {t["id"]: t for t in courses_task}   # keeps pandas' own types (ints in small files)
        schedule = np.full((len(room_names), 25), None)
        tr = {t["name"]: set() for t in teachers}
        for b in blocks:
            if int(b["file"]) != f:
                continue
            room, slot = int(b["room"]), int(b["slot"])
            if room_names[room] != b["room_name"]:
                raise ValueError(f"room {room} is {room_names[room]} in classrooms.xlsx, {b['room_name']} in C++")
            if schedule[room][slot] is not None:
                raise ValueError(f"two blocks in room {room} slot {slot}")
            task = task_by_id[int(b["task_id"])]
            schedule[room][slot] = {"course": task["course"], "class": task["class"],
                                    "teacher": task["teacher"], "time": int(b["weeks"])}
            tr[task["teacher"]].add(slot)
        value = obj_function.obj_func_all(schedule, path, tr, rooms_used, num_files)
        nor, ori = obj_function.obj_func_detail(schedule, path, rooms_used, tr, num_files)
        result.append((value, nor, ori))
    return result


def main():
    results = Path(sys.argv[1]) if len(sys.argv) > 1 else TOOLS.parent / "results" / "day3"
    room_names = [r["id"] for r in data_loader.data2(str(REPO / "classrooms.xlsx"))]
    scores = read_cpp_scores(results / "cpp_objective.csv")

    num_ok = 0
    worst = 0.0
    for name, cpp in scores.items():
        blocks = read_timetable(results / (name + ".csv"))
        file_names = [row["file_name"] for row in cpp["colleges"]]
        py = python_scores(blocks, file_names, room_names)

        problems = []

        def compare(what, py_value, cpp_value):
            nonlocal worst
            diff = abs(float(py_value) - float(cpp_value))
            worst = max(worst, diff)
            if diff > TOLERANCE:
                problems.append(f"{what}: python {py_value}, C++ {cpp_value}")

        detail = [0.0] * 14
        for f, (value, nor, ori) in enumerate(py):
            row = cpp["colleges"][f]
            compare(f"{row['file_name']} F", value, row["value"])
            for k in range(7):
                # obj_func_detail rounds the normalised terms to 4 decimals
                compare(f"{row['file_name']} n{k + 1}", nor[k], round(float(row[f"n{k + 1}"]), 4))
                cpp_raw = float(row[f"r{k + 1}"])
                if k == 1:
                    cpp_raw = round(cpp_raw, 2)          # obj_func_detail rounds raw p22 to 2 decimals
                compare(f"{row['file_name']} r{k + 1}", ori[k], cpp_raw)
                detail[k] += nor[k] / len(py)
                detail[7 + k] += ori[k] / len(py)

        total = sum(v for v, _, _ in py) / len(py)       # c_obj_fun
        compare("timetable F", total, cpp["all"]["value"])
        for k in range(7):
            compare(f"detail n{k + 1}", detail[k], cpp["all"][f"n{k + 1}"])
            compare(f"detail r{k + 1}", detail[7 + k], cpp["all"][f"r{k + 1}"])

        status = "OK" if not problems else "DIFF"
        num_ok += not problems
        print(f"{name:20s} F python {total:9.4f}  C++ {float(cpp['all']['value']):9.4f}  {status}")
        for p in problems[:10]:
            print("    " + p)

    print(f"\n{num_ok} / {len(scores)} timetables agree to 4 decimals (largest difference {worst:.1e})")
    sys.exit(0 if num_ok == len(scores) else 1)


if __name__ == "__main__":
    main()
