"""Statistical rollups and canonical output formatting."""
from domain import pattern_name
from search import leaderboard, filter_by_tone


def average_score(canvases):
    """Floor-average canvas scores, with an explicit empty guard."""
    if not canvases:
        return 0
    total = 0
    for canvas in canvases:
        total += canvas.score()
    return total // len(canvases)


def format_filter(canvases):
    """Render a FILTER result block."""
    lines = ["COUNT " + str(len(canvases))]
    for canvas in canvases:
        line = "MATCH " + canvas.ident + " " + str(canvas.tone)
        line += " " + pattern_name(canvas) + " " + str(canvas.score())
        lines.append(line)
    return lines


def format_report(registry):
    """Build the REPORT block from live registry aggregates."""
    canvases = registry.canvases()
    lines = [
        "TOTAL " + str(registry.count()),
        "PATTERNED " + str(registry.patterned_count()),
        "AVG_SCORE " + str(average_score(canvases)),
    ]
    ranked = leaderboard(canvases, 3)
    if not ranked:
        lines.append("TOP none")
    else:
        rank = 1
        for canvas in ranked:
            lines.append("TOP " + str(rank) + " " + canvas.ident + " " + str(canvas.score()))
            rank += 1
    return lines
