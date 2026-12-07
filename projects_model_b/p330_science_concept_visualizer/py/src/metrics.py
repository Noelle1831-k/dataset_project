"""Statistical rollups and canonical output formatting for concept records."""


def score_summary(scores):
    """Compute integer-only count, mean, median, p90, max, and min."""
    count = len(scores)
    if count == 0:
        return {
            "count": 0, "mean": 0, "median": 0, "p90": 0,
            "maximum": 0, "minimum": 0,
        }
    ordered = sorted(scores)
    total = sum(ordered)
    mean = total // count
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    p90_index = (count * 9 + 9) // 10 - 1
    if p90_index < 0:
        p90_index = 0
    if p90_index >= count:
        p90_index = count - 1
    return {
        "count": count,
        "mean": mean,
        "median": median,
        "p90": ordered[p90_index],
        "maximum": ordered[-1],
        "minimum": ordered[0],
    }


def build_report(registry):
    """Aggregate repository scale and score statistics."""
    items = registry.all_items()
    summary = score_summary([item.score for item in items])
    summary["fields"] = registry.field_count()
    return summary


def format_concept(concept):
    """Render one concept as a canonical space-separated record."""
    return (
        f"CONCEPT {concept.concept_id} {concept.field_name} "
        f"{concept.difficulty} {concept.depth} {concept.score} {concept.title}"
    )


def format_report(summary):
    """Render the REPORT aggregate line in fixed key order."""
    return (
        f"REPORT count={summary['count']} fields={summary['fields']} "
        f"avgScore={summary['mean']} medianScore={summary['median']} "
        f"p90Score={summary['p90']} maxScore={summary['maximum']} "
        f"minScore={summary['minimum']}"
    )
