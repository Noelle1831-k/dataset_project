"""Filtering, record display, ranking and statistics query handlers."""
from parser import parse_int
from store import booked_count, find_class, find_instructor
from ranking import top_classes, top_instructors
from analytics import stats_lines


def class_line(record):
    """Canonical single-line class representation."""
    average = 0
    if record["sessions"] > 0:
        average = record["quality_sum"] // record["sessions"]
    return ("CLASS " + record["id"] + " " + record["title"] + " " +
            record["instructor_id"] + " price=" + str(record["price"]) +
            " cap=" + str(record["capacity"]) + " booked=" + str(booked_count(record)) +
            " sessions=" + str(record["sessions"]) + " revenue=" + str(record["revenue"]) +
            " avg=" + str(average))


def instructor_line(record):
    """Canonical single-line instructor representation."""
    average = 0
    if record["sessions"] > 0:
        average = record["quality_sum"] // record["sessions"]
    return ("INSTRUCTOR " + record["id"] + " " + record["name"] + " skill=" +
            str(record["skill"]) + " rate=" + str(record["rate"]) + " sessions=" +
            str(record["sessions"]) + " revenue=" + str(record["revenue"]) +
            " avg=" + str(average))


def _list_classes(state, mode):
    if mode not in ("ALL", "AVAILABLE", "FULL"):
        return ["ERR SYNTAX"]
    rows = []
    for record in sorted(state["classes"], key=lambda item: item["id"]):
        used = booked_count(record)
        if mode == "AVAILABLE" and used >= record["capacity"]:
            continue
        if mode == "FULL" and used < record["capacity"]:
            continue
        rows.append(class_line(record))
    return ["LIST CLASSES " + mode + " count=" + str(len(rows))] + rows


def _list_instructors(state, mode):
    if mode not in ("ALL", "IDLE", "ACTIVE"):
        return ["ERR SYNTAX"]
    rows = []
    for record in sorted(state["instructors"], key=lambda item: item["id"]):
        if mode == "IDLE" and record["sessions"] != 0:
            continue
        if mode == "ACTIVE" and record["sessions"] == 0:
            continue
        rows.append(instructor_line(record))
    return ["LIST INSTRUCTORS " + mode + " count=" + str(len(rows))] + rows


def handle_query(state, args):
    """Route a QUERY subcommand and return all response lines."""
    if not args:
        return ["ERR SYNTAX"]
    sub = args[0]
    if sub == "STATS" and len(args) == 1:
        return stats_lines(state)
    if sub == "SHOW" and len(args) == 3:
        if args[1] == "CLASS":
            record = find_class(state, args[2])
            return [class_line(record)] if record is not None else ["ERR NOT_FOUND"]
        if args[1] == "INSTRUCTOR":
            record = find_instructor(state, args[2])
            return [instructor_line(record)] if record is not None else ["ERR NOT_FOUND"]
        return ["ERR SYNTAX"]
    if sub == "LIST" and len(args) in (2, 3):
        mode = "ALL" if len(args) == 2 else args[2]
        if args[1] == "CLASSES":
            return _list_classes(state, mode)
        if args[1] == "INSTRUCTORS":
            return _list_instructors(state, mode)
        return ["ERR SYNTAX"]
    if sub == "TOP" and len(args) == 3:
        count = parse_int(args[2], 1, 20)
        if count is None:
            return ["ERR RANGE"]
        if args[1] == "CLASSES":
            return top_classes(state, count)
        if args[1] == "INSTRUCTORS":
            return top_instructors(state, count)
        return ["ERR SYNTAX"]
    return ["ERR SYNTAX"]
