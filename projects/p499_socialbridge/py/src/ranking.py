"""Deterministic professional ranking with stable multi-key tie breaks."""

import parser
import store


def professional_rows(store_obj, limit):
    rows = []
    for profile in store_obj.profiles.values():
        if profile["role"] != "pro":
            continue
        accepted = store.accepted_for_pro(store_obj, profile["id"])
        rows.append((profile["id"], accepted, profile["score"]))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    if len(rows) > limit:
        rows = rows[:limit]
    return rows


def render_ranking(store_obj, limit):
    rows = professional_rows(store_obj, limit)
    lines = ["RANKING " + str(len(rows))]
    for ident, accepted, score in rows:
        lines.append("{} {} {}".format(ident, accepted, score))
    return "\n".join(lines)


def run_rank(store_obj, args):
    if len(args) != 1:
        return "ERR ARGS"
    limit = parser.in_range(args[0], 1, 20)
    if limit is None:
        return "ERR ARGS"
    return render_ranking(store_obj, limit)
