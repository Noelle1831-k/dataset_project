"""Statistical rollups and deterministic report formatting."""


def median(values):
    """Non-negative integer median, flooring even pairs."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest lower 90th percentile using integer indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(9 * len(ordered)) // 10]


def modal_action(clips):
    """Most frequent action, lexicographic tie-break, NONE when empty."""
    counts = {}
    for clip in clips:
        counts[clip["action"]] = counts.get(clip["action"], 0) + 1
    if not counts:
        return "NONE"
    return sorted(counts.items(), key=lambda pair: (-pair[1], pair[0]))[0][0]


def report_lines(clips):
    """Build the full integer-only portfolio report."""
    count = len(clips)
    if count == 0:
        return ["COUNT 0",
                "SUMMARY count=0 total_dur=0 mean_score=0 median_score=0 p90_score=0 top_action=NONE"]
    total_dur = sum(clip["dur"] for clip in clips)
    scores = [clip["score"] for clip in clips]
    total_score = sum(scores)
    mean = total_score // count
    lines = [f"COUNT {count}",
             (f"SUMMARY count={count} total_dur={total_dur} mean_score={mean} "
              f"median_score={median(scores)} p90_score={percentile90(scores)} "
              f"top_action={modal_action(clips)}")]
    return lines
