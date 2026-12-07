"""Connected-component pattern evaluation and deterministic leaderboard sorting."""

import parser
import query

NAMES = {1: "SINGLE", 2: "PAIR", 3: "TRIO", 4: "QUAD"}


def build_mask(st, pid, letter=None):
    """Build a visited mask that already blocks cells outside the component set."""
    size = parser.BOARD_SIZE
    mask = [[False for _ in range(size)] for _ in range(size)]
    for r in range(size):
        for c in range(size):
            if st.owner(r, c) != pid:
                mask[r][c] = True
            elif letter is not None and st.cell(r, c) != letter:
                mask[r][c] = True
    return mask


def component_size(st, r, c):
    """Size of the same-owner same-letter component containing (r, c)."""
    letter = st.cell(r, c)
    owner = st.owner(r, c)
    mask = build_mask(st, owner, letter)
    cells = query.scan_component(st, r, c, mask)
    return len(cells)


def components_of(st, pid):
    """Enumerate every 4-connected same-letter group owned by pid."""
    mask = build_mask(st, pid)
    groups = []
    for r in range(parser.BOARD_SIZE):
        for c in range(parser.BOARD_SIZE):
            if mask[r][c]:
                continue
            groups.append(query.scan_component(st, r, c, mask))
    return groups


def pattern_points(size, value):
    """Component value uses the tile letter multiplied by its size plus a bonus."""
    points = size * value
    if size >= 3:
        points += size * 2
    return points


def pattern_name(size):
    """Map a component size onto its public pattern label."""
    if size >= 5:
        return "CLUSTER"
    label = NAMES.get(size)
    if label is None:
        return "SINGLE"
    return label


def best_pattern(st, pid):
    """Select the highest scoring component, tie-broken by size then name."""
    groups = components_of(st, pid)
    best = None
    for group in groups:
        size = len(group)
        letter = st.cell(group[0][0], group[0][1])
        value = parser.TILE_VALUES[letter]
        points = pattern_points(size, value)
        name = pattern_name(size)
        if best is None:
            best = (name, points, size)
            continue
        if points > best[1]:
            best = (name, points, size)
        elif points == best[1] and size < best[2]:
            best = (name, points, size)
        elif points == best[1] and size == best[2] and name < best[0]:
            best = (name, points, size)
    if best is None:
        return ("NONE", 0)
    return (best[0], best[1])


def cmd_pattern(st, args):
    """PATTERN pid -> label and points of that player's best component."""
    if len(args) != 1:
        return "ERR BAD_ARGS"
    pid = parser.parse_pid(args[0])
    if not st.valid_pid(pid):
        return "ERR BAD_PID"
    name, points = best_pattern(st, pid)
    return "PATTERN P%d %s %d" % (pid, name, points)


def cmd_rank(st, args):
    """RANK -> pid:score pairs ordered by score desc, then pid asc."""
    if len(args) != 0:
        return "ERR BAD_ARGS"
    if st.n_players == 0:
        return "ERR NO_INIT"
    rows = []
    for pid in range(1, st.n_players + 1):
        rows.append((pid, st.scores[pid]))
    rows.sort(key=lambda row: (-row[1], row[0]))
    text = ",".join("P%d:%d" % (pid, score) for pid, score in rows)
    return "RANK " + text
