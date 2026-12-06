"""Deterministic threat scoring, verdict bands and top-K ranking."""

import parser


def popcount(value):
    bits = 0
    mask = value
    while mask > 0:
        bits += mask & 1
        mask >>= 1
    return bits


def threat_of(rec):
    weight = parser.CLASS_WEIGHT[rec.cls]
    base = rec.score * weight // 100
    size_bonus = rec.size // 256
    if size_bonus > 10:
        size_bonus = 10
    total = base + popcount(rec.flags) * 3 + size_bonus
    if total > 100:
        return 100
    return total


def verdict_of(threat):
    if threat >= 85:
        return "critical"
    if threat >= 65:
        return "high"
    if threat >= 40:
        return "medium"
    if threat >= 15:
        return "low"
    return "benign"


def action_of(threat):
    if threat >= 85:
        return "quarantine"
    if threat >= 65:
        return "isolate"
    if threat >= 40:
        return "review"
    if threat >= 15:
        return "monitor"
    return "allow"


def cmd_top(tokens, st):
    if not parser.validate_arity(tokens, 2):
        return parser.error_line("ARG_COUNT")
    limit = parser.parse_int(tokens[1], 1, 1000)
    if limit is None:
        return parser.error_line("BAD_INT")
    ranked = []
    for rec in st.all():
        ranked.append((threat_of(rec), rec.score, rec.fid, rec))
    ranked.sort(key=lambda row: (-row[0], -row[1], row[2]))
    if not ranked:
        return ["EMPTY"]
    lines = []
    count = 0
    for row in ranked:
        if count >= limit:
            break
        count += 1
        lines.append("RANK " + str(count) + " " + row[2] + " " +
                     str(row[0]) + " " + verdict_of(row[0]))
    return lines
