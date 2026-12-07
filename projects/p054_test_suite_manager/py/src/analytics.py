"""Integer-only aggregate statistics and the STATS report line."""

DURATION_MAX = 100000


def mean_score(cases):
    """Floor integer mean so no floating point ever enters the engine."""
    count = len(cases)
    if count == 0:
        return 0
    total = 0
    for holder in cases:
        total += holder.score()
    return total // count


def lower_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def over_budget_count(st):
    count = 0
    for sid in sorted(st.suites):
        budget = st.suite_budget(sid)
        used = st.fold_durations(sid)
        if used > budget:
            count += 1
    return count


def cmd_stats(st, hist, toks):
    if len(toks) > 1:
        return ["ERR ARG"]
    cases = list(st.cases.values())
    durations = [holder.duration for holder in cases]
    total_duration = 0
    for value in durations:
        total_duration += value
    line = "STATS cases=%d suites=%d total_duration=%d mean_score=%d p50_duration=%d over_budget=%d" % (
        len(cases),
        st.suite_count(),
        total_duration,
        mean_score(cases),
        lower_median(durations),
        over_budget_count(st),
    )
    return [line]
