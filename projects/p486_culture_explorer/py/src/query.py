"""Predicate filtering and ordered listing."""


def match(rec, medium, culture):
    if medium != "*" and rec["medium"] != medium:
        return False
    if culture != "*" and rec["culture"] != culture:
        return False
    return True


def list_items(store, medium, culture):
    out = []
    for rec in store.ordered():
        if match(rec, medium, culture):
            out.append(rec)
    return out


def render(rows):
    lines = ["LIST %d" % len(rows)]
    for rec in rows:
        lines.append(
            "ROW %s %s %s %d %d"
            % (rec["id"], rec["medium"], rec["culture"], rec["year"], rec["score"])
        )
    return lines
