"""Filtered listing over the id-ordered task store."""

import store as store_mod
from parser import is_word, parse_status


def matches(task, status_filter, member_filter):
    if status_filter != "ALL" and store_mod.status_of(task) != status_filter:
        return False
    if member_filter != "ALL" and task["assignee"] != member_filter:
        return False
    return True


def resolve_filters(tokens):
    if len(tokens) == 1:
        return "ALL", "ALL", None
    if len(tokens) != 3:
        return None, None, "ERR SYNTAX"
    status_filter = parse_status(tokens[1])
    if status_filter is None:
        return None, None, "ERR ARG"
    if tokens[2].upper() == "ALL":
        return status_filter, "ALL", None
    if not is_word(tokens[2]):
        return None, None, "ERR ARG"
    return status_filter, tokens[2], None


def format_row(task):
    return "T %d %s %s %d %d %d %d %s" % (
        task["id"],
        task["title"],
        task["assignee"],
        task["priority"],
        task["deadline"],
        task["effort"],
        task["progress"],
        store_mod.status_of(task),
    )


def list_tasks(state, tokens):
    status_filter, member_filter, error = resolve_filters(tokens)
    if error is not None:
        return [error]
    rows = []
    for task in state["tasks"]:
        if matches(task, status_filter, member_filter):
            rows.append(format_row(task))
    return ["LIST %d" % len(rows)] + rows
