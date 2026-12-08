"""Predicate filtering, deterministic ordering and top-K leaderboards."""
import metrics
from lexer import int_field, no_extra_keys, word_field

FILTER_FIELDS = ("players", "difficulty", "resources", "missions", "targets", "score")
PREDICATES = ("lt", "lte", "gt", "gte", "eq")
SORT_FIELDS = ("id", "players", "difficulty", "resources", "missions", "targets", "score")


def fail(code):
    return ["ERR " + code]


def field_value(challenge, field):
    """Read a filterable numeric projection of a challenge."""
    if field == "score":
        return metrics.score_of(challenge)
    if field == "missions":
        return challenge.mission_count()
    if field == "targets":
        return challenge.targets()
    if field == "players":
        return challenge.players
    if field == "difficulty":
        return challenge.difficulty
    if field == "resources":
        return challenge.resources
    return 0


def passes(actual, op, expected):
    """Evaluate one comparison with explicit branch order."""
    if op == "lt":
        return actual < expected
    if op == "lte":
        return actual <= expected
    if op == "gt":
        return actual > expected
    if op == "gte":
        return actual >= expected
    return actual == expected


def sort_rows(rows, field):
    """Descending numeric sort with ascending id as final tie-break."""
    if field == "id":
        return sorted(rows, key=lambda row: row.cid)
    return sorted(rows, key=lambda row: (-field_value(row, field), row.cid))


def filter_command(registry, pairs):
    """FILTER handler: validate, scan, order, limit and render."""
    allowed = ("field", "op", "value", "board", "sort", "limit")
    if not no_extra_keys(pairs, allowed):
        return fail("ARG")
    if "field" not in pairs or "op" not in pairs or "value" not in pairs:
        return fail("ARG")
    field, code = word_field(pairs, "field", FILTER_FIELDS)
    if code:
        return fail(code)
    op, code = word_field(pairs, "op", PREDICATES)
    if code:
        return fail(code)
    wanted, code = int_field(pairs, "value", -100000, 100000)
    if code:
        return fail(code)
    board, code = word_field(pairs, "board", ("ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE"),
                             required=False)
    if code:
        return fail(code)
    order, code = word_field(pairs, "sort", SORT_FIELDS, required=False)
    if code:
        return fail(code)
    limit, code = int_field(pairs, "limit", 1, 50, required=False)
    if code:
        return fail(code)
    rows = []
    for challenge in registry.all():
        if board is not None and challenge.board != board:
            continue
        if passes(field_value(challenge, field), op, wanted):
            rows.append(challenge)
    rows = sort_rows(rows, order or "score")
    if limit is None:
        limit = 10
    rows = rows[:limit]
    lines = ["OK FILTER count=%d" % len(rows)]
    for challenge in rows:
        lines.append(metrics.render_row(challenge, metrics.score_of(challenge)))
    return lines


def leaderboard_command(registry, pairs):
    """LEADERBOARD handler: score/mission/target/id multi-key ranking."""
    allowed = ("k", "board")
    if not no_extra_keys(pairs, allowed):
        return fail("ARG")
    k, code = int_field(pairs, "k", 1, 10)
    if code:
        return fail(code)
    board, code = word_field(pairs, "board", ("ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE"),
                             required=False)
    if code:
        return fail(code)
    eligible = []
    for challenge in registry.all():
        if board is not None and challenge.board != board:
            continue
        eligible.append(challenge)
    eligible.sort(key=lambda row: (-metrics.score_of(row), -row.mission_count(),
                                   -row.targets(), row.cid))
    eligible = eligible[:k]
    scores = []
    lines = ["OK LEADERBOARD count=%d" % len(eligible)]
    rank = 0
    for challenge in eligible:
        rank += 1
        value = metrics.score_of(challenge)
        scores.append(value)
        lines.append("RANK %d id=%s score=%d tier=%s" %
                     (rank, challenge.cid, value, metrics.tier_of(value)))
    lines.append(metrics.render_summary(scores))
    return lines
