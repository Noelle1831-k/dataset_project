"""Mutating commands: tile placement, tile removal and invariant guards."""

import analytics
import history
import parser
import ranking


def resolve_target(args):
    """Accept `pid r c tile` or the compact `pid r,c tile` argument shape."""
    if len(args) == 4:
        coord = parser.parse_coord_pair(args[1], args[2])
        return args[0], args[1], args[2], coord, args[3]
    if len(args) == 3:
        coord = parser.parse_cell(args[1])
        return args[0], None, None, coord, args[2]
    return None, None, None, None, None


def cmd_place(st, args):
    pid_text, rtext, ctext, coord, tile_text = resolve_target(args)
    if pid_text is None:
        return "ERR BAD_ARGS"
    pid = parser.parse_pid(pid_text)
    if not st.valid_pid(pid):
        return "ERR BAD_PID"
    if rtext is not None:
        r = parser.parse_int(rtext)
        c = parser.parse_int(ctext)
        if r is None or c is None:
            return "ERR BAD_ARGS"
        if not st.in_range(r, c):
            return "ERR OUT_OF_RANGE"
        coord = (r, c)
    if coord is None:
        return "ERR BAD_ARGS"
    parsed = parser.parse_tile(tile_text)
    if parsed is None:
        return "ERR BAD_TILE"
    tile, value = parsed
    r, c = coord
    if st.cell(r, c) != ".":
        return "ERR OCCUPIED"
    gain = analytics.place_gain(st, r, c, tile, value)
    st.set_cell(r, c, tile, pid)
    st.counts[pid] += 1
    st.bump(pid, gain)
    st.played += 1
    history.record_place(st, pid, r, c, tile, gain)
    return "OK %d" % gain


def cmd_remove(st, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    pid = parser.parse_pid(args[0])
    if not st.valid_pid(pid):
        return "ERR BAD_PID"
    r = parser.parse_int(args[1])
    c = parser.parse_int(args[2])
    if r is None or c is None:
        return "ERR BAD_ARGS"
    if not st.in_range(r, c):
        return "ERR OUT_OF_RANGE"
    tile = st.cell(r, c)
    if tile == ".":
        return "ERR EMPTY"
    if st.owner(r, c) != pid:
        return "ERR NOT_OWNER"
    penalty = -parser.TILE_VALUES[tile]
    if ranking.component_size(st, r, c) >= 3:
        penalty -= 3
    st.clear_cell(r, c)
    st.counts[pid] -= 1
    st.bump(pid, penalty)
    history.record_remove(st, pid, r, c, tile, penalty)
    return "OK %d" % penalty
