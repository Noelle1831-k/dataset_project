"""Deterministic multi-key layer ranking with stable tie-breaking."""
import analytics
import parser


def rank_entries(app, k):
    """Sort by score desc, opacity desc, layer id asc and take top k."""
    entries = []
    for layer in app.layers:
        area = analytics.net_area(app, layer)
        score = (area * layer.opacity) // 10000
        entries.append((layer, area, score))
    entries.sort(key=lambda item: (-item[2], -item[0].opacity, item[0].id))
    if k < len(entries):
        entries = entries[:k]
    return entries


def handle_rank(app, toks):
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    if not app.active:
        return ["ERR STATE"]
    k = parser.parse_int(toks[1])
    if k is None:
        return ["ERR ARG"]
    if k < 1:
        return ["ERR RANGE"]
    if not app.layers:
        return ["ERR EMPTY"]
    lines = []
    entries = rank_entries(app, k)
    pos = 1
    for layer, area, score in entries:
        lines.append("RANK {} {} {} {}".format(pos, layer.id, score, area))
        pos += 1
    return lines
