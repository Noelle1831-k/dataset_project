"""Read-only queries: single roll lookup and action-log windows."""

import parser
import store


def describe_roll(rec):
    """Render one stored roll record in protocol form."""
    body = ",".join(str(face) for face in rec["dice"])
    return ("QUERY %d DICE=%s TOTAL=%d SCORE=%d KIND=%s"
            % (rec["id"], body, rec["total"], rec["score"], rec["kind"]))


def run_log(st, toks, wanted):
    """Print the last `wanted` action entries oldest-first."""
    total = len(st["actions"])
    start = total - wanted
    if start < 0:
        start = 0
    lines = []
    idx = start
    while idx < total:
        item = st["actions"][idx]
        lines.append("LOG %d %s %s" % (item["seq"], item["label"], item["detail"]))
        idx += 1
    lines.append("OK LOG n=%d" % (total - start))
    return "\n".join(lines)


def run_query(st, toks):
    if not st["ready"]:
        return parser.fail("E_STATE")
    if len(toks) < 2 or len(toks) > 3:
        return parser.fail("E_ARGS")
    if len(toks) == 3:
        if toks[1] != "LOG":
            return parser.fail("E_ARGS")
        wanted = parser.parse_int(toks[2])
        if wanted is None:
            return parser.fail("E_ARGS")
        if wanted < 1 or wanted > 64:
            return parser.fail("E_RANGE")
        return run_log(st, toks, wanted)
    rid = parser.parse_int(toks[1])
    if rid is None:
        return parser.fail("E_ARGS")
    if rid < 1:
        return parser.fail("E_RANGE")
    idx = store.find_roll(st, rid)
    if idx < 0:
        return parser.fail("E_NOTFOUND")
    return describe_roll(st["rolls"][idx])
