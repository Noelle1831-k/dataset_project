"""Role filtered class scans and record formatting."""

from ranking import class_score, sorted_classes


def matches_role(item, role):
    if item.role == role:
        return True
    return False


def select_by_role(items, role):
    selected = []
    for item in items:
        if matches_role(item, role):
            selected.append(item)
    return selected


def format_class(item):
    score = class_score(item)
    return "CLASS %s %s %s %d %d %d %d %d" % (
        item.cid, item.name, item.role,
        item.atk, item.dfn, item.util, item.cost, score)


def query_role(store, role):
    items = sorted_classes(store)
    selected = select_by_role(items, role)
    lines = ["QUERY role=%s count=%d" % (role, len(selected))]
    for item in selected:
        lines.append(format_class(item))
    return lines
