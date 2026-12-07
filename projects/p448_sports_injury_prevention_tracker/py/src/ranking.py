"""Deterministic warm-up plan knapsack and athlete ranking."""

import analytics
import parser


def select_plan(state, athlete, budget):
    """0/1 knapsack over the athlete's sport; returns (ids, secs, value)."""
    items = state.exercises_of(athlete.sport)
    if not items:
        return [], 0, 0
    dp = [0] * (budget + 1)
    choice = [[0] * (budget + 1) for _ in range(len(items))]
    for idx, exercise in enumerate(items):
        weight = exercise.secs
        value = exercise.load * 100 + exercise.secs // 10
        for cap in range(budget, weight - 1, -1):
            candidate = dp[cap - weight] + value
            if candidate > dp[cap]:
                dp[cap] = candidate
                choice[idx][cap] = 1
    chosen = []
    cap = budget
    idx = len(items) - 1
    while idx >= 0:
        if choice[idx][cap]:
            exercise = items[idx]
            chosen.append(exercise.eid)
            cap -= exercise.secs
        idx -= 1
    chosen.reverse()
    total_secs = 0
    for eid in chosen:
        total_secs += state.get_exercise(eid).secs
    return chosen, total_secs, dp[budget]


def rank_scores(state, sport, limit):
    """Sort by score descending then athlete id ascending."""
    scores = []
    for athlete in state.athletes_of(sport):
        injuries = state.injuries_of(athlete.aid)
        scores.append((analytics.score_of(athlete, injuries), athlete.aid))
    scores.sort(key=lambda pair: (-pair[0], pair[1]))
    return scores[:limit]


def format_scores(scores):
    if not scores:
        return "-"
    parts = []
    for score, aid in scores:
        parts.append("%s:%d" % (aid, score))
    return ",".join(parts)


def rank_line(state, tokens):
    if not parser.arity(tokens, 3):
        return "ERR ARG"
    sport = tokens[1]
    limit = parser.parse_int(tokens[2], 1, 100)
    if not parser.is_name(sport) or limit is None:
        return "ERR ARG"
    scores = rank_scores(state, sport, limit)
    return "RANK %s %d %s" % (sport, len(scores), format_scores(scores))
