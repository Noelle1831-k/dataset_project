"""Filtering and range scans over the condition collection."""

from parser import ParseError, parse_severity, parse_word


def selected_conditions(store, args):
    """Resolve LIST arguments into a deterministic ordered sequence."""
    if len(args) == 0:
        return list(store.conditions.values())
    if len(args) == 2:
        if args[0].upper() == "SYM":
            symptom = parse_word(args[1].lower())
            result = []
            for condition in store.conditions.values():
                if symptom in condition.symptoms:
                    result.append(condition)
            return result
        low = parse_severity(args[0])
        high = parse_severity(args[1])
        if low > high:
            raise ParseError("RANGE")
        result = []
        for condition in store.conditions.values():
            if condition.severity >= low and condition.severity <= high:
                result.append(condition)
        return result
    raise ParseError("SYNTAX")


def list_conditions(store, args):
    """Format a filtered condition listing with an explicit terminator."""
    conditions = selected_conditions(store, args)
    conditions.sort(key=lambda item: (-item.severity, item.cond_id))
    lines = []
    for condition in conditions:
        lines.append("COND %s %s %d %d %s" % (
            condition.cond_id,
            condition.name,
            condition.severity,
            condition.cost,
            condition.csv(),
        ))
    lines.append("END %d" % len(conditions))
    return lines
