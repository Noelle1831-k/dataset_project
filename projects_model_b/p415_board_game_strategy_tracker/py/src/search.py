"""Predicate filtering, multi-key sorting, and top-K selection."""


def matches(strategy, spec):
    if spec["archetype"] is not None and strategy.archetype != spec["archetype"]:
        return False
    return strategy.score >= spec["min_score"]


def score_key(strategy):
    return (-strategy.score, strategy.ident)


def identity_key(strategy):
    return strategy.ident


def apply_limit(rows, limit):
    if limit < 1:
        return []
    return rows[:limit]


def filter_strategies(strategies, spec):
    rows = [strategy for strategy in strategies if matches(strategy, spec)]
    if spec["sort"] == "id":
        rows.sort(key=identity_key)
    else:
        rows.sort(key=score_key)
    return apply_limit(rows, spec["limit"])
