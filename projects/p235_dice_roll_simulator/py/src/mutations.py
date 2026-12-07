"""State-changing commands: INIT, ROLL and DROP."""

import parser
import ranking
import store
from history import push_snapshot, record_action


def run_init(st, toks):
    if len(toks) != 4:
        return parser.fail("E_ARGS")
    dice = parser.parse_int(toks[1])
    sides = parser.parse_int(toks[2])
    seed = parser.parse_int(toks[3])
    if dice is None or sides is None or seed is None:
        return parser.fail("E_ARGS")
    if dice < 1 or dice > 8 or sides < 2 or sides > 100:
        return parser.fail("E_RANGE")
    if seed < 0 or seed > 2147483646:
        return parser.fail("E_RANGE")
    store.reset_state(st, dice, sides, seed)
    record_action(st, "INIT", "dice=%d sides=%d" % (dice, sides))
    return "OK INIT dice=%d sides=%d seed=%d" % (dice, sides, seed)


def run_roll(st, toks):
    if not st["ready"]:
        return parser.fail("E_STATE")
    if len(toks) != 2:
        return parser.fail("E_ARGS")
    count = parser.parse_int(toks[1])
    if count is None:
        return parser.fail("E_ARGS")
    if count < 1 or count > 50:
        return parser.fail("E_RANGE")
    if len(st["rolls"]) + count > store.MAX_ROLLS:
        return parser.fail("E_FULL")
    push_snapshot(st, "ROLL", "count=%d" % count)
    lines = []
    batch_sum = 0
    for _ in range(count):
        dice = []
        for _ in range(st["dice"]):
            dice.append(store.next_value(st))
        total = sum(dice)
        score, kind = ranking.score_roll(dice, total, st["sides"])
        rec = {
            "id": st["next_id"],
            "dice": dice,
            "total": total,
            "score": score,
            "kind": kind,
        }
        st["next_id"] += 1
        st["rolls"].append(rec)
        batch_sum += total
        body = " ".join(str(face) for face in dice)
        lines.append("ROLL %d %s TOTAL=%d SCORE=%d KIND=%s"
                     % (rec["id"], body, total, score, kind))
    record_action(st, "ROLL", "count=%d" % count)
    lines.append("OK ROLL n=%d sum=%d" % (count, batch_sum))
    return "\n".join(lines)


def run_drop(st, toks):
    if not st["ready"]:
        return parser.fail("E_STATE")
    if len(toks) != 2:
        return parser.fail("E_ARGS")
    rid = parser.parse_int(toks[1])
    if rid is None:
        return parser.fail("E_ARGS")
    if rid < 1:
        return parser.fail("E_RANGE")
    idx = store.find_roll(st, rid)
    if idx < 0:
        return parser.fail("E_NOTFOUND")
    push_snapshot(st, "DROP", "id=%d" % rid)
    del st["rolls"][idx]
    record_action(st, "DROP", "id=%d" % rid)
    return "OK DROP %d" % rid
