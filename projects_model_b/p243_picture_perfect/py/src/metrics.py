"""Integer statistical rollups plus canonical output formatters."""

P90 = 90


def mean_of(values):
    """Non-negative floor mean; 0 for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Lower-middle order statistic of an already sorted sample."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def percentile_of(values, percent):
    """Nearest-rank percentile over an already sorted sample."""
    if not values:
        return 0
    rank = (percent * len(values) + 99) // 100 - 1
    if rank < 0:
        rank = 0
    if rank >= len(values):
        rank = len(values) - 1
    return values[rank]


def aggregates(pieces, counts):
    """REPORT rollup over currently placed tiles only."""
    values = sorted(p.fit for p in pieces if p.placed)
    best = values[-1] if values else 0
    best_id = 0
    for piece in pieces:
        if piece.placed and piece.fit == best:
            best_id = piece.pid
            break
    perfect = sum(1 for p in pieces if p.placed and p.fit == 100)
    return {
        "pieces": counts["pieces"],
        "placed": counts["placed"],
        "idle": counts["idle"],
        "mean": mean_of(values),
        "median": median_of(values),
        "p90": percentile_of(values, P90),
        "best": best,
        "best_id": best_id,
        "perfect": perfect,
    }


def render_register(data):
    """Canonical success line for REGISTER."""
    return "OK REGISTER id=%d slot=%d,%d" % (data["id"], data["row"], data["col"])


def render_status(kind, data):
    """Canonical success line for PLACE and ROTATE."""
    return "OK %s id=%d rot=%d fit=%d grade=%d" % (kind, data["id"], data["rot"], data["fit"], data["grade"])


def render_remove(data):
    """Canonical success line for REMOVE."""
    return "OK REMOVE id=%d" % data["id"]


def render_rollback(data):
    """Canonical success line for ROLLBACK."""
    return "OK ROLLBACK applied=%d remaining=%d" % (data["applied"], data["remaining"])


def render_filter(pieces):
    """Multi-line FILTER block terminated by END."""
    lines = ["FILTER count=%d" % len(pieces)]
    for piece in pieces:
        lines.append("PIECE id=%d slot=%d,%d rot=%d state=%s fit=%d" % (
            piece.pid, piece.row, piece.col, piece.rot, piece.state(), piece.fit))
    lines.append("END")
    return lines


def render_report(agg):
    """Single-line REPORT aggregate."""
    return ("REPORT pieces=%d placed=%d idle=%d mean=%d median=%d p90=%d best=%d best_id=%d perfect=%d" % (
        agg["pieces"], agg["placed"], agg["idle"], agg["mean"], agg["median"],
        agg["p90"], agg["best"], agg["best_id"], agg["perfect"]))


def render_error(code):
    """Canonical recoverable error line."""
    return "ERR %s" % code
