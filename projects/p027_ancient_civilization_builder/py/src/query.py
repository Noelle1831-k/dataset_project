def kind_score(kind):
    if kind == "TEMPLE":
        return 50
    if kind == "MARKET":
        return 20
    return 0


def structure_score(item):
    return item["level"] * 100 + item["workers"] * 3 + kind_score(item["kind"])


def visible_items(state, include_all):
    out = []
    for it in state["items"]:
        if include_all or it["active"]:
            out.append(it)
    return out


def sort_by_id(items):
    return sorted(items, key=lambda it: it["id"])


def list_lines(state, include_all):
    items = sort_by_id(visible_items(state, include_all))
    lines = []
    for it in items:
        active = 1 if it["active"] else 0
        lines.append("%d %s %d %d %d" % (it["id"], it["kind"], it["level"], it["workers"], active))
    lines.append("END %d" % len(items))
    return lines


def filter_by_kind(state, kind):
    out = []
    for it in state["items"]:
        if it["active"] and it["kind"] == kind:
            out.append(it)
    return out


def filter_by_min_level(state, level):
    out = []
    for it in state["items"]:
        if it["active"] and it["level"] >= level:
            out.append(it)
    return out
