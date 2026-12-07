"""Urgency scoring and deterministic top-K ranking."""

import parser
import query


def urgency_score(task):
    return (task["priority"] * 10000 - task["deadline"] // 10
            - task["duration"] // 2)


def rank_key(task):
    return (-urgency_score(task), task["deadline"], task["id"])


def ranked(state, limit):
    tasks = query.pending_tasks(state)
    tasks.sort(key=rank_key)
    result = tasks[:limit]
    lines = ["RANK %d" % len(result)]
    position = 1
    for task in result:
        lines.append("R %d %s %d %d %d %d" % (
            position, task["id"], task["priority"], task["duration"],
            task["deadline"], urgency_score(task)))
        position += 1
    return lines


def rank_command(state, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    limit = parser.parse_uint(tokens[1], 1, 500)
    if limit is None:
        return ["ERR ARG"]
    return ranked(state, limit)
