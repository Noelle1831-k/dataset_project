"""Aggregate catalog statistics using exact integer arithmetic only."""

from parser import normalize_domain


def median_of(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def stats_scenes(store, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    domain_tok = args[0]
    if domain_tok == "*":
        domain = None
    else:
        domain = normalize_domain(domain_tok)
        if domain is None:
            return "ERR BAD_DOMAIN"
    ids = []
    for sid in store.ids():
        scene = store.get(sid)
        if domain is None or scene.domain == domain:
            ids.append(sid)
    selected = set(ids)
    durations = []
    complexities = []
    total_duration = 0
    total_layers = 0
    for sid in ids:
        scene = store.get(sid)
        durations.append(scene.duration)
        complexities.append(scene.complexity)
        total_duration += scene.duration
        total_layers += scene.layers
    count = len(ids)
    average = 0 if count == 0 else total_duration // count
    median = median_of(durations)
    max_complexity = 0 if count == 0 else max(complexities)
    link_count = 0
    for key in store.edges:
        pair = key.split("\x1f")
        if pair[0] in selected and pair[1] in selected:
            link_count += 1
    return "OK STATS %d %d %d %d %d %d %d" % (
        count, total_duration, average, median,
        max_complexity, total_layers, link_count)
