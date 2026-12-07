#!/usr/bin/env python3
"""
clean_data.py - make cleaned copies of the GA_RG_HH data for the C++ port (UCSP Solve).

Reads   <repo>/data/small_new/*.xlsx
        <repo>/data/large_new/*.xlsx
        <repo>/classrooms.xlsx
Writes  <repo>/data/small_new_Clean/*.xlsx            + classrooms.xlsx + cleaning_report.txt
        <repo>/data/large_new_clean/*.xlsx            + classrooms.xlsx + cleaning_report.txt
The original files are never modified.

Cleaning rules (see the project doc "data-audit.md"):
  R1  Same sheets and columns in every file, in this order:
        CT_test : id, class, course, teacher, time, type, cr_type, start_week
        CL      : id, name
        M_T     : id, name, like1, like3
        M_C     : id, name, like
        CR      : id, name, type, sec      (small files only; dropped from data1_4, because
                                            every large instance uses classrooms.xlsx)
      Dropped: CL.num (never used), Chinese label columns ('cn' / unnamed), CR notes,
      empty unnamed columns, CT_test 'Total credits hours' (always 2 x time).
      Small files get an id column (1..n) where it was missing.
  R2  Large files: names are made unique across colleges by prefixing the college tag
      (data1_4 -> D1_, data2 -> D2_, ..., data10 -> D10_) in CL, M_T, M_C and CT_test.
      The authors' code keeps colleges separate, so this changes no result.
  R3  Fully blank rows are removed (the leftover template rows in small CT_test).
  R4  A blank start_week becomes 1 (every other task starts in week 1).
  R5  Courses / teachers / classes used in CT_test but not defined are added with neutral
      preferences (course like 0,0,0,0,0; teacher like1 0,0,0,0,0 and like3 0).
      In the authors' code a neutral entry behaves exactly like a missing one.
  R6  Unused classes / teachers / courses are KEPT: F2 averages over every CL row and the
      F3 normalisation uses the number of M_T rows, so removing them changes the objective.
  Values are normalised: ids, time, start_week, sec and like3 become integers; list fields
  (class, cr_type, like, like1) become "a,b,c" text without spaces; numeric names stay numbers.

Usage:
  python clean_data.py                      # repo found relative to this script
  python clean_data.py --repo "C:/.../UCSP_GA_RG_HH-master"
"""

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

import openpyxl
from openpyxl import Workbook

SCHEMA = {
    "CT_test": ["id", "class", "course", "teacher", "time", "type", "cr_type", "start_week"],
    "CL": ["id", "name"],
    "M_T": ["id", "name", "like1", "like3"],
    "M_C": ["id", "name", "like"],
    "CR": ["id", "name", "type", "sec"],
}
SHEET_ORDER = ["CT_test", "CL", "M_T", "M_C", "CR"]
ROOM_TYPES = {"lc", "mc", "bc", "ml", "ll", "pg"}
PREF_VALUES = {-1, 0, 1}
NEUTRAL5 = "0,0,0,0,0"

SMALL_OUT = "small_new_Clean"
LARGE_OUT = "large_new_clean"


class DataError(Exception):
    pass


# ----------------------------------------------------------------------------- value helpers
def is_blank(v):
    return v is None or (isinstance(v, str) and v.strip() == "")


def as_int(v, where):
    if isinstance(v, bool):
        raise DataError(f"{where}: expected an integer, got {v!r}")
    if isinstance(v, int):
        return v
    if isinstance(v, float) and v.is_integer():
        return int(v)
    if isinstance(v, str) and re.fullmatch(r"\s*-?\d+(\.0+)?\s*", v):
        return int(float(v))
    raise DataError(f"{where}: expected an integer, got {v!r}")


def as_name(v):
    """Names/ids: numbers stay numbers (small files), text is trimmed."""
    if isinstance(v, float) and v.is_integer():
        return int(v)
    if isinstance(v, str):
        v = v.strip()
        if re.fullmatch(r"-?\d+", v):
            return int(v)
    return v


def split_list(v):
    if isinstance(v, float) and v.is_integer():
        v = int(v)
    return [p.strip() for p in str(v).split(",") if p.strip() != ""]


def norm_pref(v, where, length=5):
    parts = split_list(v)
    try:
        vals = [int(p) for p in parts]
    except ValueError:
        raise DataError(f"{where}: preference {v!r} is not a list of integers")
    if len(vals) != length or any(x not in PREF_VALUES for x in vals):
        raise DataError(f"{where}: preference {v!r} must be {length} values from -1/0/1")
    return ",".join(str(x) for x in vals)


# ----------------------------------------------------------------------------- reading
def read_sheet(ws):
    """Return (header, rows as dicts of named columns, blank row count, dropped-column info)."""
    raw = [list(r) for r in ws.iter_rows(values_only=True)]
    if not raw:
        return [], [], 0, {}
    header = raw[0]
    rows, blank_rows = [], []
    dropped = Counter()
    for excel_row, r in enumerate(raw[1:], start=2):
        r = r + [None] * (len(header) - len(r))
        if all(is_blank(c) for c in r):
            blank_rows.append(excel_row)
            continue
        d = {"_row": excel_row}
        for i, col in enumerate(header):
            if col is None:
                if not is_blank(r[i]):
                    dropped[f"(unnamed col {i + 1})"] += 1
                continue
            d[str(col).strip()] = r[i]
        rows.append(d)
    return header, rows, blank_rows, dropped


def compress(rows):
    """[34,35,36,40] -> '34-36,40'"""
    if not rows:
        return "-"
    out, a, b = [], rows[0], rows[0]
    for x in rows[1:]:
        if x == b + 1:
            b = x
        else:
            out.append(f"{a}-{b}" if a != b else str(a))
            a = b = x
    out.append(f"{a}-{b}" if a != b else str(a))
    return ",".join(out)


def college_tag(stem):
    m = re.match(r"data(\d+)", stem)
    if not m:
        raise DataError(f"cannot derive a college tag from file name {stem!r}")
    return f"D{m.group(1)}"


# ----------------------------------------------------------------------------- cleaning
def clean_workbook(src, tag, room_types):
    """Clean one workbook. Returns (sheets dict name -> list of row lists, report lines, stats)."""
    wb = openpyxl.load_workbook(src, read_only=True, data_only=True)
    raw = {ws.title: read_sheet(ws) for ws in wb.worksheets}
    wb.close()

    rep = []
    fname = src.name

    def pre(n):
        return f"{tag}_{n}" if tag else n

    for needed in ["CT_test", "CL", "M_T", "M_C"]:
        if needed not in raw:
            raise DataError(f"{fname}: sheet {needed} is missing")

    # report blank rows and dropped columns
    for sh in SHEET_ORDER:
        if sh not in raw or (sh == "CR" and tag):
            continue
        header, rows, blanks, dropped_unnamed = raw[sh]
        named = [str(c).strip() for c in header if c is not None]
        extra = [c for c in named if c not in SCHEMA[sh]]
        missing_cols = [c for c in SCHEMA[sh] if c not in named]
        dropped = {c: sum(1 for r in rows if not is_blank(r.get(c))) for c in extra}
        dropped.update(dropped_unnamed)
        if blanks:
            rep.append(f"  {sh}: removed {len(blanks)} blank rows (Excel rows {compress(blanks)})")
        if dropped:
            rep.append(f"  {sh}: dropped columns " + ", ".join(f"{c} [{n} values]" for c, n in dropped.items()))
        if missing_cols:
            if missing_cols == ["id"]:
                rep.append(f"  {sh}: added id column (1..n)")
            else:
                raise DataError(f"{fname} {sh}: required columns missing: {missing_cols}")

    def where(sh, r, col):
        return f"{fname} {sh} row {r['_row']} col {col}"

    def require(sh, r, col):
        v = r.get(col)
        if is_blank(v):
            raise DataError(f"{where(sh, r, col)}: value is blank")
        return v

    out = {}
    stats = {}

    # --- CL
    cl_names, cl_rows = set(), []
    for r in raw["CL"][1]:
        n = pre(as_name(require("CL", r, "name")))
        if n in cl_names:
            raise DataError(f"{where('CL', r, 'name')}: duplicate class {n!r}")
        cl_names.add(n)
        cl_rows.append([len(cl_rows) + 1, n])

    # --- M_T
    mt_names, mt_rows = set(), []
    for r in raw["M_T"][1]:
        n = pre(as_name(require("M_T", r, "name")))
        if n in mt_names:
            raise DataError(f"{where('M_T', r, 'name')}: duplicate teacher {n!r}")
        like1 = norm_pref(require("M_T", r, "like1"), where("M_T", r, "like1"))
        like3 = as_int(require("M_T", r, "like3"), where("M_T", r, "like3"))
        if like3 not in PREF_VALUES:
            raise DataError(f"{where('M_T', r, 'like3')}: like3 must be -1/0/1, got {like3}")
        mt_names.add(n)
        mt_rows.append([len(mt_rows) + 1, n, like1, like3])

    # --- M_C
    mc_names, mc_rows = set(), []
    for r in raw["M_C"][1]:
        n = pre(as_name(require("M_C", r, "name")))
        if n in mc_names:
            raise DataError(f"{where('M_C', r, 'name')}: duplicate course {n!r}")
        like = norm_pref(require("M_C", r, "like"), where("M_C", r, "like"))
        mc_names.add(n)
        mc_rows.append([len(mc_rows) + 1, n, like])

    # --- CR (small files only; large instances all use the shared classrooms.xlsx)
    cr_rows = None
    local_room_types = room_types
    if "CR" in raw and tag:
        rep.append(f"  CR: sheet dropped ({len(raw['CR'][1])} rooms) - large instances use classrooms.xlsx")
    if "CR" in raw and not tag:
        cr_rows, seen = [], set()
        for r in raw["CR"][1]:
            n = as_name(require("CR", r, "name"))
            t = str(require("CR", r, "type")).strip()
            if t not in ROOM_TYPES:
                raise DataError(f"{where('CR', r, 'type')}: unknown room type {t!r}")
            if n in seen:
                raise DataError(f"{where('CR', r, 'name')}: duplicate room {n!r}")
            seen.add(n)
            sec = as_int(r.get("sec"), where("CR", r, "sec")) if not is_blank(r.get("sec")) else 1
            cr_rows.append([len(cr_rows) + 1, n, t, sec])
        local_room_types = {row[2] for row in cr_rows}

    # --- CT_test
    ct_rows, ids = [], []
    filled_sw = []
    for r in raw["CT_test"][1]:
        tid = as_int(require("CT_test", r, "id"), where("CT_test", r, "id"))
        classes = [pre(as_name(c)) for c in split_list(require("CT_test", r, "class"))]
        if len(set(classes)) != len(classes):
            raise DataError(f"{where('CT_test', r, 'class')}: class listed twice")
        course = pre(as_name(require("CT_test", r, "course")))
        teacher = pre(as_name(require("CT_test", r, "teacher")))
        time = as_int(require("CT_test", r, "time"), where("CT_test", r, "time"))
        if time <= 0:
            raise DataError(f"{where('CT_test', r, 'time')}: time must be > 0")
        ttype = str(require("CT_test", r, "type")).strip()
        cr_type = split_list(require("CT_test", r, "cr_type"))
        bad = [t for t in cr_type if t not in local_room_types]
        if bad:
            raise DataError(f"{where('CT_test', r, 'cr_type')}: no rooms of type {bad}")
        if is_blank(r.get("start_week")):
            sw = 1
            filled_sw.append(r["_row"])
        else:
            sw = as_int(r["start_week"], where("CT_test", r, "start_week"))
        ids.append(tid)
        ct_rows.append([tid, ",".join(str(c) for c in classes), course, teacher, time,
                        ttype, ",".join(cr_type), sw])
    if len(set(ids)) != len(ids):
        raise DataError(f"{fname} CT_test: duplicate task ids")
    if filled_sw:
        rep.append(f"  CT_test: blank start_week set to 1 (Excel rows {compress(filled_sw)})")

    # --- R5: add referenced-but-undefined entities (in order of first use)
    def first_use(values):
        seen, out_ = set(), []
        for v in values:
            if v not in seen:
                seen.add(v)
                out_.append(v)
        return out_

    def parse_back(s):
        return as_name(s) if not tag else s

    used_classes = first_use(parse_back(c) for row in ct_rows for c in str(row[1]).split(","))
    used_teachers = first_use(row[3] for row in ct_rows)
    used_courses = first_use(row[2] for row in ct_rows)

    add_cl = [c for c in used_classes if c not in cl_names]
    add_mt = [t for t in used_teachers if t not in mt_names]
    add_mc = [c for c in used_courses if c not in mc_names]
    for c in add_cl:
        cl_rows.append([len(cl_rows) + 1, c])
    for t in add_mt:
        mt_rows.append([len(mt_rows) + 1, t, NEUTRAL5, 0])
    for c in add_mc:
        mc_rows.append([len(mc_rows) + 1, c, NEUTRAL5])
    for label, added in [("CL", add_cl), ("M_T", add_mt), ("M_C", add_mc)]:
        if added:
            shown = ", ".join(str(x) for x in added[:12]) + (" ..." if len(added) > 12 else "")
            rep.append(f"  {label}: added {len(added)} undefined entries with neutral preferences: {shown}")

    if tag:
        rep.append(f"  names prefixed with '{tag}_' in CL, M_T, M_C and CT_test")

    out["CT_test"] = ct_rows
    out["CL"] = cl_rows
    out["M_T"] = mt_rows
    out["M_C"] = mc_rows
    if cr_rows is not None:
        out["CR"] = cr_rows

    stats = {"tasks": len(ct_rows), "classes": len(cl_rows), "teachers": len(mt_rows),
             "courses": len(mc_rows), "rooms": len(cr_rows) if cr_rows is not None else None,
             "src_classes": len(raw["CL"][1]), "src_teachers": len(raw["M_T"][1]),
             "src_courses": len(raw["M_C"][1]), "src_tasks": len(raw["CT_test"][1]),
             "used_classes": len(used_classes), "used_teachers": len(used_teachers),
             "used_courses": len(used_courses)}
    return out, rep, stats


def write_workbook(path, sheets):
    wb = Workbook()
    wb.remove(wb.active)
    for sh in SHEET_ORDER:
        if sh not in sheets:
            continue
        ws = wb.create_sheet(sh)
        ws.append(SCHEMA[sh])
        for row in sheets[sh]:
            ws.append(row)
        if sh == "CT_test":       # keep list fields as text even for a single class like "6"
            for (cell,) in ws.iter_rows(min_row=2, min_col=2, max_col=2):
                cell.value = str(cell.value)
                cell.number_format = "@"
    wb.save(path)


# ----------------------------------------------------------------------------- verification
def verify(path, expect, room_types):
    """Re-open a written file and check schema, blanks and references. Returns a list of problems."""
    problems = []
    wb = openpyxl.load_workbook(path, read_only=True, data_only=True)
    sheets = {}
    for ws in wb.worksheets:
        rows = [list(r) for r in ws.iter_rows(values_only=True)]
        sheets[ws.title] = rows
    wb.close()
    for sh in sheets:
        if sh not in SCHEMA:
            problems.append(f"unexpected sheet {sh}")
            continue
        if list(sheets[sh][0]) != SCHEMA[sh]:
            problems.append(f"{sh}: header {sheets[sh][0]} != {SCHEMA[sh]}")
        for i, r in enumerate(sheets[sh][1:], start=2):
            if any(is_blank(c) for c in r):
                problems.append(f"{sh} row {i}: blank cell")
    rec = {sh: [dict(zip(SCHEMA[sh], r)) for r in rows[1:]] for sh, rows in sheets.items() if sh in SCHEMA}
    cl = {r["name"] for r in rec["CL"]}
    mt = {r["name"] for r in rec["M_T"]}
    mc = {r["name"] for r in rec["M_C"]}
    rt = {r["type"] for r in rec["CR"]} if "CR" in rec else room_types
    for r in rec["CT_test"]:
        for c in str(r["class"]).split(","):
            if as_name(c) not in cl and c not in cl:
                problems.append(f"task {r['id']}: class {c} undefined")
        if r["teacher"] not in mt:
            problems.append(f"task {r['id']}: teacher {r['teacher']} undefined")
        if r["course"] not in mc:
            problems.append(f"task {r['id']}: course {r['course']} undefined")
        for t in str(r["cr_type"]).split(","):
            if t not in rt:
                problems.append(f"task {r['id']}: room type {t} has no rooms")
    for key, sh in [("tasks", "CT_test"), ("classes", "CL"), ("teachers", "M_T"), ("courses", "M_C")]:
        if len(rec[sh]) != expect[key]:
            problems.append(f"{sh}: {len(rec[sh])} rows written, expected {expect[key]}")
    names = (cl, mt, mc)
    return problems, names


# ----------------------------------------------------------------------------- driver
def large_sort_key(p):
    m = re.match(r"data(\d+)", p.stem)
    return (int(m.group(1)) if m else 999, p.stem)


def process_folder(src_dir, dst_dir, files, tagged, room_types, header_lines):
    dst_dir.mkdir(parents=True, exist_ok=True)
    report = list(header_lines)
    table = []
    all_names = {"class": Counter(), "teacher": Counter(), "course": Counter()}
    ok = True
    for f in files:
        tag = college_tag(f.stem) if tagged else None
        sheets, rep, st = clean_workbook(f, tag, room_types)
        out_path = dst_dir / f.name
        write_workbook(out_path, sheets)
        problems, (cl, mt, mc) = verify(out_path, st, room_types)
        for kind, s in zip(("class", "teacher", "course"), (cl, mt, mc)):
            all_names[kind].update(s)
        report.append(f"\n{f.name}" + (f"   (college tag {tag})" if tag else ""))
        report.extend(rep or ["  no changes needed"])
        if problems:
            ok = False
            report.append("  VERIFY FAILED:")
            report.extend("    " + p for p in problems[:20])
        else:
            report.append("  verified: schema, no blank cells, all references resolve")
        table.append((f.name, st))
    if tagged:
        dup = {k: [n for n, c in v.items() if c > 1] for k, v in all_names.items()}
        if any(dup.values()):
            ok = False
            report.append(f"\nNAMES STILL SHARED BETWEEN FILES: { {k: v[:5] for k, v in dup.items() if v} }")
        else:
            report.append("\nAll class, teacher and course names are unique across the large files.")
    report.append("\nSummary (rows written; source rows; used by tasks)")
    report.append(f"  {'file':<14}{'tasks':>7}{'classes':>16}{'teachers':>16}{'courses':>16}")
    for name, st in table:
        report.append(f"  {name:<14}{st['tasks']:>7}"
                      f"{st['classes']:>6} ({st['src_classes']:>3};{st['used_classes']:>3})"
                      f"{st['teachers']:>6} ({st['src_teachers']:>3};{st['used_teachers']:>3})"
                      f"{st['courses']:>6} ({st['src_courses']:>3};{st['used_courses']:>3})")
    (dst_dir / "cleaning_report.txt").write_text("\n".join(report) + "\n", encoding="utf-8")
    return ok, report


def main():
    here = Path(__file__).resolve()
    default_repo = here.parents[3] / "UCSP_GA_RG_HH-master" if len(here.parents) > 3 else None
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", type=Path, default=default_repo,
                    help="folder of the authors' repo (contains data/ and classrooms.xlsx)")
    args = ap.parse_args()
    repo = args.repo
    if repo is None or not (repo / "data" / "small_new").is_dir():
        sys.exit(f"Cannot find data/small_new under {repo}. Pass --repo.")

    data = repo / "data"
    small = sorted((data / "small_new").glob("*.xlsx"))
    large = sorted((data / "large_new").glob("*.xlsx"), key=large_sort_key)
    rooms_src = repo / "classrooms.xlsx"

    # shared rooms for the large instances
    sheets, rep, st = clean_workbook_rooms(rooms_src)
    room_types = {r[2] for r in sheets["CR"]}

    common = ["Generated by clean_data.py. Originals are untouched.",
              "Rules: uniform columns, blank rows removed, blank start_week -> 1,",
              "undefined courses/teachers/classes added with neutral preferences, unused rows kept."]

    ok_small, rep_small = process_folder(data / "small_new", data / SMALL_OUT, small, False, room_types,
                                         [f"Source: {data / 'small_new'}"] + common)
    ok_large, rep_large = process_folder(data / "large_new", data / LARGE_OUT, large, True, room_types,
                                         [f"Source: {data / 'large_new'} + {rooms_src.name}"] + common
                                         + ["Names prefixed with the college tag (data1_4 -> D1_, data2 -> D2_, ...)."])
    write_workbook(data / LARGE_OUT / "classrooms.xlsx", sheets)
    write_workbook(data / SMALL_OUT / "classrooms.xlsx", sheets)   # the authors' code uses it for small too
    rep_small.append(f"\nclassrooms.xlsx: {len(sheets['CR'])} rooms copied. Note: the authors' code "
                     "schedules small instances in these 384 rooms too; the 60-room CR sheet in each "
                     "small file is kept but is not read by GA_RG_HH.py.")
    (data / SMALL_OUT / "cleaning_report.txt").write_text("\n".join(rep_small) + "\n", encoding="utf-8")
    rep_large.append(f"\nclassrooms.xlsx: {len(sheets['CR'])} rooms copied "
                     f"({dict(Counter(r[2] for r in sheets['CR']))})")
    (data / LARGE_OUT / "cleaning_report.txt").write_text("\n".join(rep_large) + "\n", encoding="utf-8")

    print("\n".join(rep_small))
    print("\n" + "=" * 80 + "\n")
    print("\n".join(rep_large))
    print("\nDone." if ok_small and ok_large else "\nFINISHED WITH PROBLEMS - see above.")
    sys.exit(0 if ok_small and ok_large else 1)


def clean_workbook_rooms(src):
    wb = openpyxl.load_workbook(src, read_only=True, data_only=True)
    header, rows, blanks, _ = read_sheet(wb["CR"])
    wb.close()
    out, seen = [], set()
    for r in rows:
        n = as_name(r.get("name"))
        t = str(r.get("type")).strip()
        if is_blank(n) or t not in ROOM_TYPES:
            raise DataError(f"{src.name} CR row {r['_row']}: bad room {r}")
        if n in seen:
            raise DataError(f"{src.name} CR row {r['_row']}: duplicate room {n!r}")
        seen.add(n)
        sec = as_int(r["sec"], f"{src.name} CR row {r['_row']} sec") if not is_blank(r.get("sec")) else 1
        out.append([len(out) + 1, n, t, sec])
    return {"CR": out}, [], {"rooms": len(out)}


if __name__ == "__main__":
    try:
        main()
    except DataError as e:
        sys.exit(f"DATA ERROR: {e}")
