from store import all_hits, distinct_sounds, distinct_steps


def score_event(state, hit):
    grid = state.grid
    half = grid // 2
    quantized = ((hit["step"] + half) // grid) * grid
    if quantized > 63:
        quantized = 63
    downbeat = 20 if hit["step"] % grid == 0 else 0
    swing_bonus = state.swing // 10 if hit["step"] % 2 == 1 else 0
    return hit["vel"] * 100 + (63 - quantized) * 5 + downbeat + swing_bonus


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def compute_stats(state):
    hits = all_hits(state)
    count = len(hits)
    velocities = [hit["vel"] for hit in hits]
    steps = [hit["step"] for hit in hits]
    total = sum(velocities)
    return {
        "hits": count,
        "sounds": distinct_sounds(state),
        "steps": distinct_steps(state),
        "total_vel": total,
        "mean_vel": total // count if count else 0,
        "median_vel": median_value(velocities),
        "min_step": min(steps) if steps else -1,
        "max_step": max(steps) if steps else -1,
        "density_bp": count * 10000 // 64,
    }


def format_stats(stats):
    return (
        f"S hits={stats['hits']} sounds={stats['sounds']} steps={stats['steps']} "
        f"total_vel={stats['total_vel']} mean_vel={stats['mean_vel']} "
        f"median_vel={stats['median_vel']} min_step={stats['min_step']} "
        f"max_step={stats['max_step']} density_bp={stats['density_bp']}"
    )
