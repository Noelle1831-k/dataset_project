def sort_field(rec):
    duration = rec["dur"]
    return duration


def rank_key(rec):
    duration = sort_field(rec)
    return (-duration, rec["id"])


def rank(records, k):
    ordered = sorted(records, key=rank_key)
    if k > 0 and len(ordered) > k:
        ordered = ordered[:k]
    return ordered


def winner(records):
    ordered = rank(records, 1)
    if len(ordered) == 0:
        return None
    return ordered[0]


def format_rank(ordered):
    lines = ["OK %d" % len(ordered)]
    pos = 0
    for rec in ordered:
        pos += 1
        lines.append("%d %s %s %d" % (pos, rec["id"], rec["mode"], rec["dur"]))
    return "\n".join(lines)
