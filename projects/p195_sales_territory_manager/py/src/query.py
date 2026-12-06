"""Filtering, range scans and listing views over the territory registry."""

import parser


def terr_line(item):
    """Render one territory record as a stable single line."""
    who = item.rep if item.rep is not None else "-"
    return "TERR " + item.tid + " " + str(item.quota) + " " + str(item.sales) + " " + item.region + " " + who + " " + item.name


def sorted_terrs(store_obj):
    """All territories ordered by ascending identifier."""
    keys = sorted(store_obj.terrs.keys())
    out = []
    for key in keys:
        out.append(store_obj.terrs[key])
    return out


def cmd_query(store_obj, rest):
    """QUERY ALL | QUERY REP <id> | QUERY REGION <region> | QUERY <terr>"""
    tokens = parser.tokenize(rest)
    if len(tokens) == 0:
        return ["ERR ARGS"]
    head = tokens[0]
    if head == "ALL":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        lines = []
        for item in sorted_terrs(store_obj):
            lines.append(terr_line(item))
        if not lines:
            return ["OK EMPTY"]
        return lines
    if head == "REP":
        if len(tokens) != 2:
            return ["ERR ARGS"]
        rep = store_obj.rep(tokens[1])
        if rep is None:
            return ["ERR NOENT"]
        held = store_obj.assigned_terrs(rep.rid)
        total = 0
        for item in held:
            total += item.sales
        active = 1 if rep.active else 0
        lines = ["REP " + rep.rid + " " + str(active) + " " + str(len(held)) + " " + str(total) + " " + rep.name]
        for item in held:
            lines.append(terr_line(item))
        return lines
    if head == "REGION":
        if len(tokens) != 2:
            return ["ERR ARGS"]
        region = tokens[1]
        if not parser.valid_region(region):
            return ["ERR ARGS"]
        hits = []
        sales = 0
        quota = 0
        for key in store_obj.terrs:
            item = store_obj.terrs[key]
            if item.region != region:
                continue
            hits.append(item)
            sales += item.sales
            quota += item.quota
        if not hits:
            return ["OK EMPTY"]
        lines = ["REGION " + region + " " + str(len(hits)) + " " + str(sales) + " " + str(quota)]
        for item in sorted_terrs(store_obj):
            if item.region == region:
                lines.append(terr_line(item))
        return lines
    if len(tokens) != 1:
        return ["ERR ARGS"]
    item = store_obj.terr(tokens[0])
    if item is None:
        return ["ERR NOENT"]
    return [terr_line(item)]
