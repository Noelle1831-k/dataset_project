"""Reporting and aggregate statistics formatting."""

import ranking
import store

STATUS_NAMES = ("READY", "WON", "GAMEOVER")


def status_name(code):
    if 0 <= code < len(STATUS_NAMES):
        return STATUS_NAMES[code]
    return "UNKNOWN"


def state_lines(game):
    lines = [
        "STATE %d %d %d %d %d %d %s"
        % (game.w, game.h, game.moves_left, game.score,
           game.cleared, game.target, status_name(game.status))
    ]
    for r in range(game.h):
        row = [str(game.get(r, c)) for c in range(game.w)]
        lines.append("ROW %d %s" % (r, " ".join(row)))
    return lines


def stats_lines(game):
    counts = game.color_counts()
    top = ranking.top_color(counts)
    colors = " ".join("%d:%d" % (i, counts[i]) for i in range(game.colors))
    header = (
        "STATS cells=%d moves=%d score=%d cleared=%d combo=%d max_combo=%d "
        "target=%d status=%s"
        % (game.w * game.h, game.moves_left, game.score, game.cleared,
           game.combo, game.max_combo, game.target, status_name(game.status))
    )
    return [header, "COLORS " + colors, "TOP %d %d" % (top, counts[top])]


def scan_line(candidates):
    if not candidates:
        return "SCAN 0 -1 -1 -1 -1 0"
    best = ranking.best_swap(candidates)
    return "SCAN %d %d %d %d %d %d" % (
        len(candidates), best["r1"], best["c1"], best["r2"],
        best["c2"], best["matches"])
