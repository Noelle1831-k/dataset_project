"""Predicate filtering, multi-key sorting, and top-K leaderboards."""
import lexer

STRING_FIELDS = ("id", "asset", "category", "status")
NUMERIC_FIELDS = ("severity", "confidence", "score", "alert")
ALL_FIELDS = STRING_FIELDS + NUMERIC_FIELDS


def parse_filters(tokens):
    """Validate filter tokens and return decoded predicates or an error code."""
    if len(tokens) > 4:
        return (None, "ARG")
    predicates = []
    for token in tokens:
        parsed = lexer.parse_filter(token)
        if parsed is None:
            return (None, "ARG")
        key, operator, text = parsed
        if key not in ALL_FIELDS:
            return (None, "FIELD")
        if key in STRING_FIELDS:
            if operator != "=":
                return (None, "ARG")
            predicates.append((key, operator, text))
        else:
            value = lexer.parse_int(text)
            if value is None:
                return (None, "ARG")
            predicates.append((key, operator, value))
    return (predicates, None)


def _value(finding, key):
    if key == "id":
        return finding.ident
    if key == "alert":
        return finding.alert
    return getattr(finding, key)


def matches(finding, predicates):
    """Evaluate all predicates with short-circuit AND semantics."""
    for key, operator, expected in predicates:
        actual = _value(finding, key)
        if operator == "=" and actual != expected:
            return False
        if operator == ">=" and actual < expected:
            return False
        if operator == "<=" and actual > expected:
            return False
        if operator == ">" and actual <= expected:
            return False
        if operator == "<" and actual >= expected:
            return False
    return True


def filter_findings(registry, predicates):
    """Return matching findings in deterministic ID order."""
    rows = [item for item in registry.sorted_items()
            if matches(item, predicates)]
    return rows


def ranking_key(finding):
    return (-finding.score, -finding.severity, finding.ident)


def leaderboard(registry, top):
    """Rank by score, severity, then ascending ID for stable ties."""
    ranked = sorted(registry.items.values(), key=ranking_key)[:top]
    return ranked
