"""Combo classification, integer scoring and deterministic top-K ranking."""

import parser
import store


def sorted_faces(dice):
    """Insertion sort faces ascending, returning an independent array."""
    arr = list(dice)
    n = len(arr)
    for i in range(1, n):
        cur = arr[i]
        j = i - 1
        while j >= 0 and arr[j] > cur:
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = cur
    return arr


def is_straight(arr):
    """True when a sorted face array advances by exactly one each step."""
    i = 1
    while i < len(arr):
        if arr[i] != arr[i - 1] + 1:
            return False
        i += 1
    return True


def score_roll(dice, total, sides):
    """Return (score, kind) using the documented priority ladder."""
    arr = sorted_faces(dice)
    n = len(arr)
    if n >= 2 and arr[0] == arr[n - 1]:
        return total * 10 + n * sides * 5, "UNIFORM"
    if n >= 3 and is_straight(arr):
        return total * 10 + 25 + n * 3, "STRAIGHT"
    if total * 5 >= 4 * n * sides:
        return total * 10 + 15, "HIGH"
    return total * 10, "PLAIN"


def better(a, b):
    """Strict ordering: score desc, total desc, id asc."""
    if a["score"] != b["score"]:
        return a["score"] > b["score"]
    if a["total"] != b["total"]:
        return a["total"] > b["total"]
    return a["id"] < b["id"]


def rank_rolls(rolls, k):
    """Selection-sort a copy and keep the first k entries."""
    arr = list(rolls)
    n = len(arr)
    for i in range(n):
        pick = i
        for j in range(i + 1, n):
            if better(arr[j], arr[pick]):
                pick = j
        if pick != i:
            arr[i], arr[pick] = arr[pick], arr[i]
    return arr[:k]


def run_rank(st, toks):
    if not st["ready"]:
        return parser.fail("E_STATE")
    if len(toks) != 2:
        return parser.fail("E_ARGS")
    k = parser.parse_int(toks[1])
    if k is None:
        return parser.fail("E_ARGS")
    if k < 1 or k > store.MAX_ROLLS:
        return parser.fail("E_RANGE")
    chosen = rank_rolls(st["rolls"], k)
    lines = []
    for pos in range(len(chosen)):
        rec = chosen[pos]
        lines.append("RANK %d %d %d %d KIND=%s"
                     % (pos + 1, rec["id"], rec["score"], rec["total"], rec["kind"]))
    lines.append("OK RANK k=%d" % len(chosen))
    return "\n".join(lines)
