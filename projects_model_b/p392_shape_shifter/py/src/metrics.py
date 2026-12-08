"""Integer statistical rollups and canonical output rendering."""

from domain import board_state

EVIDENCE = ("EXACT", "PARTIAL", "MISMATCH", "OFF")


def evaluate(records, piece_count, slots):
    """Compute counts, score, basis points and piece statistics."""
    exact = sum(1 for rec in records if rec["label"] == "EXACT")
    partial = sum(1 for rec in records if rec["label"] == "PARTIAL")
    mismatch = sum(1 for rec in records if rec["label"] == "MISMATCH")
    off = sum(1 for rec in records if rec["label"] == "OFF")
    points = [rec["points"] for rec in records]
    total = 0
    for value in points:
        total += value
    fit_bp = total * 10000 // max(1, slots * 100)
    if fit_bp > 10000:
        fit_bp = 10000
    mean = total // len(points) if points else 0
    ordered = sorted(points)
    if ordered:
        median = ordered[(len(ordered) - 1) // 2]
        index = (9 * len(ordered) + 9) // 10 - 1
        p90 = ordered[min(index, len(ordered) - 1)]
    else:
        median = 0
        p90 = 0
    threshold = mean // 2
    outliers = sum(1 for value in points if value < threshold)
    state = board_state(piece_count, exact, slots)
    return {
        "state": state,
        "exact": exact,
        "partial": partial,
        "mismatch": mismatch,
        "off": off,
        "slots": slots,
        "pieces": piece_count,
        "score": total,
        "fit_bp": fit_bp,
        "mean": mean,
        "median": median,
        "p90": p90,
        "outliers": outliers,
    }


def render_score(summary, alert):
    """Render the one-line SCORE report in a fixed field order."""
    return (
        "SCORE state={state} exact={exact} partial={partial} mismatch={mismatch} "
        "off={off} slots={slots} pieces={pieces} score={score} fit_bp={fit_bp} "
        "mean={mean} median={median} p90={p90} outliers={outliers} alert={alert}"
    ).format(alert=alert, **summary)


def render_list(records, total):
    """Render a LIST header followed by canonical piece rows."""
    lines = ["LIST count={}".format(total)]
    for rec in records:
        piece = rec["piece"]
        lines.append(
            "PIECE id={} shape={} x={} y={} rot={} fit={} class={}".format(
                piece.id, piece.shape, piece.x, piece.y, piece.rot,
                rec["points"], rec["label"]
            )
        )
    return lines
