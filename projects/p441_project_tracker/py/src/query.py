"""Filtered listing and range scans over the task table."""

import parser
import store


def matches(task, project, status_filter, minpri):
    if task["project"] != project:
        return False
    if status_filter is not None and task["status"] != status_filter:
        return False
    if minpri is not None and task["pri"] < minpri:
        return False
    return True


def select(project, status_filter, minpri):
    rows = []
    idx = 0
    while idx < len(store.tasks):
        task = store.tasks[idx]
        if matches(task, project, status_filter, minpri):
            rows.append(task)
        idx += 1
    rows.sort(key=lambda t: t["id"])
    return rows


def count_by_status(project, status):
    count = 0
    idx = 0
    while idx < len(store.tasks):
        task = store.tasks[idx]
        if task["project"] == project and task["status"] == status:
            count += 1
        idx += 1
    return count


def format_row(task):
    parts = [
        "ROW",
        task["id"],
        task["project"],
        str(task["pri"]),
        str(task["est"]),
        str(task["act"]),
        task["status"],
        task["assignee"],
        str(task["revs"]),
    ]
    return " ".join(parts)


def cmd_list(toks):
    if len(toks) < 2 or len(toks) > 4:
        return "ERR ARG"
    project = toks[1]
    if not parser.valid_project(project):
        return "ERR ARG"
    status_filter = None
    minpri = None
    if len(toks) >= 3:
        if not parser.valid_status(toks[2]):
            return "ERR ARG"
        status_filter = toks[2]
    if len(toks) == 4:
        minpri = parser.parse_range(toks[3], 1, 5)
        if minpri is None:
            return "ERR ARG"
    if not store.project_exists(project):
        return "ERR NOTFOUND"
    rows = select(project, status_filter, minpri)
    lines = []
    for task in rows:
        lines.append(format_row(task))
    lines.append("END " + str(len(rows)))
    return "\n".join(lines)
