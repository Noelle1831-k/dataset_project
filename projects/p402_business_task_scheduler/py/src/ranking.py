"""Deterministic multi-key ranking with explicit tie-breaking."""

import store as store_mod
from parser import is_word, parse_domain


def sort_key(task):
    return (task["priority"], task["deadline"], task["id"])


def candidates(state, member_filter):
    result = []
    for task in state["tasks"]:
        if store_mod.status_of(task) == store_mod.STATUS_DONE:
            continue
        if member_filter != "ALL" and task["assignee"] != member_filter:
            continue
        result.append(task)
    return result


def score_of(task):
    return (6 - task["priority"]) * 1000 - task["deadline"]


def rank(state, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    limit, err = parse_domain(tokens[1], 1, 1000)
    if err is not None:
        return [err]
    member = tokens[2]
    if member.upper() != "ALL" and not is_word(member):
        return ["ERR ARG"]
    items = candidates(state, "ALL" if member.upper() == "ALL" else member)
    items.sort(key=sort_key)
    selected = items[:limit]
    rows = []
    for position in range(len(selected)):
        task = selected[position]
        rows.append("R %d %d %d" % (position + 1, task["id"], score_of(task)))
    return ["RANK %d" % len(rows)] + rows
