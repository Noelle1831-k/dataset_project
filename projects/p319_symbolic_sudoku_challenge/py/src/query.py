"""Grid queries: candidate sets, peer conflicts and completeness checks."""

from store import SIZE, CELLS, count_conflicts, filled_count


def build_peers():
    """Precompute every cell's row, column and box neighbours."""
    peers = []
    for idx in range(CELLS):
        row = idx // SIZE
        col = idx % SIZE
        found = set()
        for other in range(SIZE):
            found.add(row * SIZE + other)
            found.add(other * SIZE + col)
        box_row = (row // 3) * 3
        box_col = (col // 3) * 3
        for dr in range(3):
            for dc in range(3):
                found.add((box_row + dr) * SIZE + box_col + dc)
        found.discard(idx)
        peers.append(tuple(sorted(found)))
    return peers

PEERS = build_peers()


def peer_values(cells, idx):
    """Collect the symbols currently occupying a cell's three units."""
    used = []
    for other in PEERS[idx]:
        value = cells[other]
        if value != 0:
            used.append(value)
    return used


def candidate_values(cells, idx):
    """Return the legal symbols for a cell in ascending order."""
    used = peer_values(cells, idx)
    values = []
    for symbol in range(1, 10):
        legal = True
        for other in used:
            if other == symbol:
                legal = False
                break
        if legal:
            values.append(symbol)
    return values


def has_conflict(cells, idx, symbol):
    """Check whether placing symbol at idx would duplicate a peer."""
    for other in PEERS[idx]:
        if cells[other] == symbol:
            return True
    return False


def candidate_total(board):
    """Sum candidate counts over all empty cells for deterministic stats."""
    total = 0
    for idx in range(CELLS):
        if board.cells[idx] == 0:
            total += len(candidate_values(board.cells, idx))
    return total


def check_status(board):
    """Build the one-line CHECK response for the current board."""
    conflicts = count_conflicts(board.cells)
    empties = CELLS - filled_count(board)
    if conflicts > 0:
        return "CHECK invalid empties=%d conflicts=%d" % (empties, conflicts)
    if empties == 0:
        return "CHECK ok complete"
    return "CHECK incomplete empties=%d conflicts=0" % empties


def is_complete(board):
    """A board is complete only when full and structurally valid."""
    return filled_count(board) == CELLS and count_conflicts(board.cells) == 0
