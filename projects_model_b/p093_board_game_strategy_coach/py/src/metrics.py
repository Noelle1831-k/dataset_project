"""Integer statistical rollups and stable leaderboard text formatting."""

from domain import advise, score_player, status_of


def summarize(ranked, total_resources, budget):
    """Compute count, floor mean, lower median, maximum and budget basis points."""
    count = len(ranked)
    scores = [score for _, score in ranked]
    total = 0
    for value in scores:
        total += value
    mean = total // count if count else 0
    median = scores[(count - 1) // 2] if count else 0
    maximum = scores[0] if count else 0
    used = total_resources * 10000 // budget if budget else 0
    return {"count": count, "mean": mean, "median": median, "max": maximum, "used": used}


def render_header(total, shown, summary):
    """Render the machine-readable statistical preamble."""
    return "LEADERBOARD total={} shown={} mean={} median={} max={} used={}".format(
        total, shown, summary["mean"], summary["median"], summary["max"], summary["used"])


def render_row(rank, player, score, target):
    """Render one ranked coaching row."""
    action, _reason = advise(player, target)
    return "RANK rank={} id={} score={} status={} action={}".format(
        rank, player.ident, score, status_of(player, target), action)


def render_rows(ranked, target):
    """Render all selected rows followed by a deterministic terminator."""
    lines = []
    rank = 1
    for player, score in ranked:
        lines.append(render_row(rank, player, score, target))
        rank += 1
    lines.append("END")
    return lines


def unused_score(player, target):
    """Expose the same score used by ranking for callers and diagnostics."""
    return score_player(player, target)
