"""Aggregate statistics and report formatting."""


def mean_of(values):
    """Integer floor mean; zero for an empty sample."""
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Lower median of a sorted copy; zero for an empty sample."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def hard_count(store):
    """Count puzzles at or above the hard difficulty threshold."""
    count = 0
    for puzzle in store.puzzles:
        if puzzle.difficulty >= 70:
            count += 1
    return count


def do_stats(store):
    """Build the aggregate STATS report line."""
    diffs = []
    solved = 0
    for puzzle in store.puzzles:
        diffs.append(puzzle.difficulty)
        if puzzle.solved == 1:
            solved += 1
    maximum = 0
    for value in diffs:
        if value > maximum:
            maximum = value
    line = ("STATS " + str(len(store.puzzles)) + " " + str(solved) + " " +
            str(store.score) + " " + str(store.gold) + " " + str(store.moves) + " " +
            str(mean_of(diffs)) + " " + str(median_of(diffs)) + " " +
            str(maximum) + " " + str(hard_count(store)))
    return [line]


def do_state(store, hist):
    """Build the current player/world STATE line."""
    line = ("STATE " + str(store.room) + " " + str(store.rooms) + " " +
            str(store.gold) + " " + str(store.score) + " " + str(store.moves) + " " +
            str(store.seq) + " " + str(hist.size()))
    return [line]
