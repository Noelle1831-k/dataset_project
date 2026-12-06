"""Board transitions plus deterministic hint and greedy solver algorithms."""

try:
    from . import analytics
    from . import history
except ImportError:
    import analytics
    import history


def swap_slots(puzzle, first, second):
    """Swap two occupied slots and record a single inverse-friendly action."""
    if first == second:
        return False
    history.record(puzzle, "swap", first, second)
    puzzle.slots[first], puzzle.slots[second] = puzzle.slots[second], puzzle.slots[first]
    return True


def rotate_piece(puzzle, slot, degrees):
    """Rotate by a positive angle and record the exact angle for rollback."""
    if degrees not in (90, 180, 270):
        return False
    piece = puzzle.slots[slot]
    history.record(puzzle, "rotate", slot, 0, degrees)
    puzzle.rotations[piece] = (puzzle.rotations[piece] + degrees) % 360
    return True


def find_hint(puzzle):
    """Evaluate rotations first, then every swap, returning the best immediate gain."""
    for slot in range(puzzle.n):
        if puzzle.slots[slot] == slot:
            piece = puzzle.slots[slot]
            rot = puzzle.rotations[piece]
            if rot != 0:
                needed = (360 - rot) % 360
                return ("rotate", slot, 0, 40)
    current = analytics.puzzle_points(puzzle)
    best_gain = 0
    best_pair = None
    for first in range(puzzle.n):
        for second in range(first + 1, puzzle.n):
            before = analytics.slot_points(puzzle, first)
            before += analytics.slot_points(puzzle, second)
            piece_a = puzzle.slots[first]
            piece_b = puzzle.slots[second]
            after = analytics.piece_points(puzzle, piece_b, first)
            after += analytics.piece_points(puzzle, piece_a, second)
            gain = after - before
            if gain > best_gain:
                best_gain = gain
                best_pair = (first, second)
    if best_pair is not None:
        return ("swap", best_pair[0], best_pair[1], best_gain)
    if current == puzzle.n * 100:
        return ("none", 0, 0, 0)
    return ("none", 0, 0, 0)


def solve_puzzle(puzzle):
    """Rotate all pieces to zero, then place each target piece left-to-right."""
    moves = 0
    for slot in range(puzzle.n):
        piece = puzzle.slots[slot]
        rot = puzzle.rotations[piece]
        if rot != 0:
            rotate_piece(puzzle, slot, (360 - rot) % 360)
            moves += 1
    for target in range(puzzle.n):
        if puzzle.slots[target] == target:
            continue
        found = target + 1
        while found < puzzle.n and puzzle.slots[found] != target:
            found += 1
        if found < puzzle.n:
            swap_slots(puzzle, target, found)
            moves += 1
    return moves
