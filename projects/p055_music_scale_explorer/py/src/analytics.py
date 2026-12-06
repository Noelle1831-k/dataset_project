"""Aggregate integer statistics over the whole registry."""


def span_bounds(scales):
    """Return (max_span, min_span) or (-1, -1) when nothing is registered."""
    if not scales:
        return -1, -1
    max_span = scales[0].span()
    min_span = scales[0].span()
    for scale in scales:
        width = scale.span()
        if width > max_span:
            max_span = width
        if width < min_span:
            min_span = width
    return max_span, min_span


def sum_notes(scales):
    """Total of every degree offset across every scale."""
    total = 0
    for scale in scales:
        for value in scale.degrees:
            total += value
    return total


def compute_stats(store):
    """Build the integer statistics payload as (label, value) pairs."""
    scales = store.all_scales()
    count = len(scales)
    plays = 0
    deg_sum = 0
    span_sum = 0
    for scale in scales:
        plays += scale.plays
        deg_sum += scale.degree_count()
        span_sum += scale.span()
    if count > 0:
        avg_deg = deg_sum // count
        avg_span = span_sum // count
    else:
        avg_deg = 0
        avg_span = 0
    max_span, min_span = span_bounds(scales)
    if count == 0:
        max_span = 0
        min_span = 0
    payload = [
        ("count", count),
        ("plays", plays),
        ("avgdeg", avg_deg),
        ("avgspan", avg_span),
        ("maxspan", max_span),
        ("minspan", min_span),
        ("sumnotes", sum_notes(scales)),
    ]
    return payload


def format_stats(store):
    """Render one STATS line with stable field ordering."""
    payload = compute_stats(store)
    parts = ["STATS"]
    for label, value in payload:
        parts.append(label + "=" + str(value))
    return " ".join(parts)
