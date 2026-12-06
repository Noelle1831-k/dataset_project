"""Undo stack: action recording, inverse replay and rollback commands."""

from parser import parse_int, arity


def depth(game):
    """Number of replayable mutations currently on the stack."""
    return len(game.history)


def replay_one(game):
    """Pop a single entry and restore the recorded player snapshot."""
    if not game.history:
        return None
    entry = game.history.pop()
    player = game.find(entry["pid"])
    if player is None:
        return entry
    before = entry["before"]
    player.restore(before)
    return entry


def cmd_undo(game, tokens):
    """UNDO <k> — roll back up to k recorded mutations."""
    if not game.ready:
        return ["ERR NO_INIT"]
    if not arity(tokens, 2):
        return ["ERR ARGS"]
    steps = parse_int(tokens[1], 1, 100)
    if steps is None:
        return ["ERR RANGE"]
    if not game.history:
        return ["ERR NO_HISTORY"]
    done = 0
    while done < steps:
        entry = replay_one(game)
        if entry is None:
            break
        done += 1
        game.undos += 1
    return ["OK UNDO " + str(done)]


def stack_summary(game):
    """Compact accounting used by the statistics report."""
    kinds = {"set": 0, "move": 0}
    for entry in game.history:
        if entry["kind"] in kinds:
            kinds[entry["kind"]] += 1
    return kinds
