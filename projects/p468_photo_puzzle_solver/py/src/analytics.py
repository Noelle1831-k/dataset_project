"""Integer-only scoring, aggregate statistics and median calculations."""


def piece_points(puzzle, piece, slot):
    """Points earned by a candidate piece when occupying a particular slot."""
    if piece != slot:
        return 0
    if puzzle.rotations[piece] == 0:
        return 100
    return 60


def slot_points(puzzle, slot):
    """Points currently contributed by one board position."""
    return piece_points(puzzle, puzzle.slots[slot], slot)


def puzzle_points(puzzle):
    total = 0
    for slot in range(puzzle.n):
        total += slot_points(puzzle, slot)
    return total


def completion_pct(puzzle):
    """Non-negative floor percentage across all target slots."""
    maximum = puzzle.n * 100
    if maximum == 0:
        return 0
    return (puzzle_points(puzzle) * 100) // maximum


def count_fixed(puzzle):
    fixed = 0
    for slot in range(puzzle.n):
        piece = puzzle.slots[slot]
        if piece == slot and puzzle.rotations[piece] == 0:
            fixed += 1
    return fixed


def mean_pct(puzzles):
    if not puzzles:
        return 0
    total = 0
    for puzzle in puzzles:
        total += completion_pct(puzzle)
    return total // len(puzzles)


def median_pct(puzzles):
    if not puzzles:
        return 0
    values = sorted(completion_pct(puzzle) for puzzle in puzzles)
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def stats_line(store):
    puzzles = store.all()
    categories = len(store.categories())
    pieces = sum(puzzle.n for puzzle in puzzles)
    solved = sum(1 for puzzle in puzzles if completion_pct(puzzle) == 100)
    average = mean_pct(puzzles)
    median = median_pct(puzzles)
    return "STATS %d %d %d %d %d %d" % (
        len(puzzles),
        categories,
        pieces,
        solved,
        average,
        median,
    )
