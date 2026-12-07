"""Filtering, range scans and listing for the QUEST query command."""

import parser
import ranking

MAX_DIFFICULTY = 10000
DEFAULT_LIMIT = 10000


def parse_filters(args):
    """Return (grade, min_diff, max_diff, limit) or an error token."""
    if len(args) == 0:
        return ("ANY", 0, MAX_DIFFICULTY, DEFAULT_LIMIT)
    if len(args) != 4:
        return "ERR BAD_ARGS"
    grade = args[0]
    if grade != "ANY" and ranking.grade_index(grade) < 0:
        return "ERR BAD_GRADE"
    low = parser.parse_uint(args[1])
    high = parser.parse_uint(args[2])
    limit = parser.parse_uint(args[3])
    if low is None or high is None or limit is None:
        return "ERR BAD_ARGS"
    if not parser.in_range(low, 0, MAX_DIFFICULTY):
        return "ERR RANGE"
    if not parser.in_range(high, 0, MAX_DIFFICULTY):
        return "ERR RANGE"
    if low > high:
        return "ERR RANGE"
    if not parser.in_range(limit, 1, parser.MAX_LIMIT):
        return "ERR RANGE"
    return (grade, low, high, limit)


def collect(store, grade, low, high):
    entries = []
    for quest in store.active():
        difficulty = ranking.compute_difficulty(quest.enemy, quest.skills, quest.time_limit)
        if difficulty < low or difficulty > high:
            continue
        if grade != "ANY" and ranking.grade_of(difficulty) != grade:
            continue
        entries.append((difficulty, quest))
    return entries


def cmd_query(store, args):
    filters = parse_filters(args)
    if isinstance(filters, str):
        print(filters)
        return
    grade, low, high, limit = filters
    entries = collect(store, grade, low, high)
    ranked = ranking.rank(entries, limit)
    print("QUERY %d" % len(ranked))
    for difficulty, quest in ranked:
        print("%s %d %s" % (quest.qid, difficulty, ranking.grade_of(difficulty)))
