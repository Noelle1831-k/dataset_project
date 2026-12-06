from store import animal_count, total_score, tracked_count
from ranking import best_score


def median_value(scores):
    if not scores:
        return 0
    ordered = sorted(scores)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def common_habitat(engine):
    counts = {}
    for animal in engine["animals"].values():
        habitat = animal["habitat"]
        counts[habitat] = counts.get(habitat, 0) + 1
    if not counts:
        return "none"
    winner = ""
    best = -1
    for habitat in sorted(counts.keys()):
        value = counts[habitat]
        if value > best:
            best = value
            winner = habitat
    return winner


def compute_stats(engine):
    count = animal_count(engine)
    score = total_score(engine)
    scores = [animal["score"] for animal in engine["animals"].values()]
    rare = 0
    for animal in engine["animals"].values():
        if animal["rarity"] >= 4:
            rare += 1
    mean = score // count if count > 0 else 0
    return {
        "animals": count,
        "tracked": tracked_count(engine),
        "score": score,
        "mean": mean,
        "median": median_value(scores),
        "top": best_score(engine),
        "rare": rare,
        "common": common_habitat(engine),
    }


def cmd_stats(engine):
    stats = compute_stats(engine)
    untracked = stats["animals"] - stats["tracked"]
    return (
        f"STATS animals={stats['animals']} tracked={stats['tracked']} untracked={untracked} "
        f"total_score={stats['score']} mean={stats['mean']} median={stats['median']} "
        f"top={stats['top']} rare={stats['rare']} common={stats['common']}"
    )
