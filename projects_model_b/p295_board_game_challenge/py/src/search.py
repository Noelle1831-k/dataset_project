"""Predicate filtering, determinant ordering and top-K selection."""
try:
    from .domain import DIFFICULTIES, STATUSES
    from .lexer import decode_choice, decode_int
except ImportError:
    from domain import DIFFICULTIES, STATUSES
    from lexer import decode_choice, decode_int

QUERY_KEYS = ("difficulty", "status", "min", "max", "sort", "order", "top")

def build_criteria(fields):
    if fields is None:
        return None
    criteria = {"difficulty": "all", "status": "all", "min": 0,
                "max": 1000000, "sort": "weighted", "order": "desc", "top": 20}
    if "difficulty" in fields:
        value = decode_choice(fields["difficulty"], ("all",) + DIFFICULTIES)
        if value is None:
            return None
        criteria["difficulty"] = value
    if "status" in fields:
        value = decode_choice(fields["status"], ("all",) + STATUSES)
        if value is None:
            return None
        criteria["status"] = value
    for key, high in (("min", 1000000), ("max", 1000000), ("top", 100)):
        if key in fields:
            value = decode_int(fields[key], 0 if key != "top" else 1, high)
            if value is None:
                return None
            criteria[key] = value
    if criteria["min"] > criteria["max"]:
        return None
    if "sort" in fields:
        value = decode_choice(fields["sort"], ("score", "weighted", "moves", "id"))
        if value is None:
            return None
        criteria["sort"] = value
    if "order" in fields:
        value = decode_choice(fields["order"], ("asc", "desc"))
        if value is None:
            return None
        criteria["order"] = value
    return criteria

def predicate(challenge, criteria):
    if criteria["difficulty"] != "all" and challenge.difficulty != criteria["difficulty"]:
        return False
    if criteria["status"] != "all" and challenge.status != criteria["status"]:
        return False
    if challenge.score < criteria["min"] or challenge.score > criteria["max"]:
        return False
    return True

def compare(left, right, criteria):
    ordering = criteria["sort"]
    descending = criteria["order"] == "desc"
    if ordering == "id":
        result = (left.cid > right.cid) - (left.cid < right.cid)
        return -result if descending else result
    if ordering == "moves":
        first_left, first_right = left.moves, right.moves
    elif ordering == "score":
        first_left, first_right = left.score, right.score
    else:
        first_left, first_right = left.weighted(), right.weighted()
    if first_left != first_right:
        result = 1 if first_left > first_right else -1
        return -result if descending else result
    if ordering == "moves":
        if left.weighted() != right.weighted():
            return -1 if left.weighted() > right.weighted() else 1
    elif left.moves != right.moves:
        return -1 if left.moves < right.moves else 1
    return (left.cid > right.cid) - (left.cid < right.cid)

def run_query(items, criteria):
    from functools import cmp_to_key
    rows = [item for item in items if predicate(item, criteria)]
    rows.sort(key=cmp_to_key(lambda a, b: compare(a, b, criteria)))
    return rows[:criteria["top"]]
