"""Read-only commands: filtered cell scans plus STATE board rendering."""

import parser


def cmd_query(st, args):
    """QUERY pid [tile] -> owner-visible counts, score and compact cell list."""
    if len(args) < 1 or len(args) > 2:
        return "ERR BAD_ARGS"
    pid = parser.parse_pid(args[0])
    if not st.valid_pid(pid):
        return "ERR BAD_PID"
    if st.n_players == 0:
        return "ERR NO_INIT"
    wanted = None
    if len(args) == 2:
        parsed = parser.parse_tile(args[1])
        if parsed is None:
            return "ERR BAD_TILE"
        wanted = parsed[0]
    cells = st.cells_of(pid)
    if wanted is not None:
        cells = [c for c in cells if c[2] == wanted]
    if not cells:
        body = "-"
    else:
        pieces = []
        for cell in cells:
            pieces.append("%d,%d:%s" % (cell[0], cell[1], cell[2]))
        body = ";".join(pieces)
    return "QUERY P%d %d %d %s" % (pid, st.counts[pid], st.scores[pid], body)


def cmd_state(st, args):
    """STATE -> one ROW line per board row, using '.' for empty cells."""
    if len(args) != 0:
        return "ERR BAD_ARGS"
    if st.n_players == 0:
        return "ERR NO_INIT"
    lines = []
    for r in range(parser.BOARD_SIZE):
        row = "".join(st.grid[r])
        lines.append("ROW %d %s" % (r, row))
    return "\n".join(lines)


def scan_component(st, r, c, visited):
    """Flood fill same-letter cells reachable from (r, c) via 4-neighbours."""
    letter = st.cell(r, c)
    stack = [(r, c)]
    visited[r][c] = True
    found = []
    while stack:
        cur = stack.pop()
        found.append(cur)
        for delta in parser.DIRS:
            nr = cur[0] + delta[0]
            nc = cur[1] + delta[1]
            if not st.in_range(nr, nc):
                continue
            if visited[nr][nc]:
                continue
            if st.cell(nr, nc) != letter:
                continue
            visited[nr][nc] = True
            stack.append((nr, nc))
    return found
