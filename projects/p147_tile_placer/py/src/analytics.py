"""Integer scoring rules and aggregate statistics reporting."""

import parser


def run_through(st, r, c, tile, dr, dc):
    """Length of the contiguous same-letter run crossing (r, c) along a axis."""
    total = 1
    nr = r + dr
    nc = c + dc
    while st.in_range(nr, nc) and st.cell(nr, nc) == tile:
        total += 1
        nr += dr
        nc += dc
    nr = r - dr
    nc = c - dc
    while st.in_range(nr, nc) and st.cell(nr, nc) == tile:
        total += 1
        nr -= dr
        nc -= dc
    return total


def place_gain(st, r, c, tile, value):
    """Immediate points: base value, neighbour bonuses and completed runs."""
    gain = value
    for delta in parser.DIRS:
        nr = r + delta[0]
        nc = c + delta[1]
        if not st.in_range(nr, nc):
            continue
        other = st.cell(nr, nc)
        if other == ".":
            continue
        if other == tile:
            gain += 2
        else:
            gain += 1
    horizontal = run_through(st, r, c, tile, 0, 1)
    if horizontal >= 3:
        gain += 3 * horizontal
    vertical = run_through(st, r, c, tile, 1, 0)
    if vertical >= 3:
        gain += 3 * vertical
    return gain


def trunc_div(num, den):
    """Integer division truncated toward zero, identical in every language port."""
    if den == 0:
        return 0
    if num < 0:
        return -((-num) // den)
    return num // den


def cmd_stats(st, args):
    """STATS -> tiles on board, placements, undos, best score and mean score."""
    if len(args) != 0:
        return "ERR BAD_ARGS"
    if st.n_players == 0:
        return "ERR NO_INIT"
    mean = trunc_div(st.score_sum(), st.n_players)
    return "STATS %d %d %d %d %d" % (
        st.total_tiles(),
        st.played,
        st.undone,
        st.best_score(),
        mean,
    )
