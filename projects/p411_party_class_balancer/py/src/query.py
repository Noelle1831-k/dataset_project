"""Filtering and stable listing of class records."""

from parser import valid_role


def select_role(items, role):
    if role is None:
        return list(items)
    return [rec for rec in items if rec.role == role]


def format_record(rec):
    return "- {} {} {} {} {}".format(rec.id, rec.role, rec.power, rec.cost, rec.synergy)


def list_records(store, tokens):
    if len(tokens) == 1:
        role = None
    elif len(tokens) == 2 and valid_role(tokens[1]):
        role = tokens[1]
    else:
        return "ERR SYNTAX" if len(tokens) > 2 else "ERR ROLE"
    chosen = select_role(store.ordered(), role)
    lines = ["LIST " + str(len(chosen))]
    for rec in chosen:
        lines.append(format_record(rec))
    return "\n".join(lines)
