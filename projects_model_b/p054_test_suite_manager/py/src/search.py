"""Predicate filtering, suite ordering and ranking helpers."""

import domain
import lexer


def parse_filters(tokens):
    """Decode `key=value` filter tokens into a criteria dict."""
    criteria = {}
    for token in tokens:
        mark = token.find("=")
        if mark <= 0:
            raise lexer.LexError("SYNTAX")
        key = token[:mark]
        value = token[mark + 1:]
        if key not in domain.FILTER_KEYS:
            raise lexer.LexError("ARG")
        if key in criteria:
            raise lexer.LexError("ARG")
        if value == "":
            raise lexer.LexError("ARG")
        if key == "suite":
            if not lexer.is_name(value):
                raise lexer.LexError("ARG")
            criteria[key] = value
        elif key == "status":
            criteria[key] = domain.decode_status(value)
        elif key == "priority":
            criteria[key] = lexer.decode_int(value, domain.PRIORITY_MIN, domain.PRIORITY_MAX)
        else:
            criteria[key] = lexer.decode_int(value, 0, domain.DURATION_MAX)
    return criteria


def matches(case, criteria):
    """Short-circuit evaluation of every active predicate."""
    if "suite" in criteria and case.suite != criteria["suite"]:
        return False
    if "status" in criteria and case.status != criteria["status"]:
        return False
    if "priority" in criteria and case.priority != criteria["priority"]:
        return False
    if "min_duration" in criteria and case.duration_ms < criteria["min_duration"]:
        return False
    if "max_duration" in criteria and case.duration_ms > criteria["max_duration"]:
        return False
    return True


def filter_cases(registry, criteria):
    """Return matching cases sorted by case id."""
    hits = []
    for case in registry.all_cases():
        if matches(case, criteria):
            hits.append(case)
    hits.sort(key=lambda item: item.case_id)
    return hits


def run_plan(cases):
    """Order a suite by priority, then duration, then id."""
    return sorted(cases, key=lambda item: (item.priority, item.duration_ms, item.case_id))


def suite_ranking(registry):
    """Rank suites by mean score, then volume, then name."""
    rows = []
    for name in registry.suite_names():
        cases = registry.suite_cases(name)
        total = 0
        for case in cases:
            total += case.score()
        rows.append((name, len(cases), total // max(1, len(cases))))
    rows.sort(key=lambda row: (-row[2], -row[1], row[0]))
    return rows
