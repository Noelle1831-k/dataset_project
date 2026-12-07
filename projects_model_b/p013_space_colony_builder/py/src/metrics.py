"""Integer statistical rollups and canonical output formatting."""
from domain import colony_capacity, colony_score, structure_level

STRUCTURE_ORDER = ("extractor", "farm", "habitat", "lab", "solar")


def summarize(scores):
    """Return count, integer mean, and lower-median for a score list."""
    if not scores:
        return (0, 0, 0)
    ordered = sorted(scores)
    count = len(ordered)
    mean = sum(ordered) // count
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    return (count, mean, median)


def structure_summary(colony):
    """Render installed structures in stable alphabetical order."""
    parts = []
    for kind in STRUCTURE_ORDER:
        level = structure_level(colony, kind)
        if level > 0:
            parts.append(f"{kind}:{level}")
    return ",".join(parts) if parts else "none"


def status_line(colony):
    """One-line canonical colony report."""
    return (
        f"STATUS id={colony.ident} planet={colony.planet} tick={colony.tick} "
        f"pop={colony.pop}/{colony_capacity(colony)} credits={colony.credits} "
        f"minerals={colony.minerals} food={colony.food} oxygen={colony.oxygen} "
        f"research={colony.research} structures={structure_summary(colony)} "
        f"score={colony_score(colony)}"
    )


def rank_lines(colonies):
    """Format the leaderboard and its deterministic score summary."""
    if not colonies:
        return ["RANK count=0 mean=0 median=0"]
    scores = [colony_score(colony) for colony in colonies]
    count, mean, median = summarize(scores)
    lines = [f"RANK count={count} mean={mean} median={median}"]
    for position, colony in enumerate(colonies, start=1):
        lines.append(f"#{position} {colony.ident} score={colony_score(colony)}")
    return lines
