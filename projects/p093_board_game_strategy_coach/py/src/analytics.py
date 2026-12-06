"""Aggregate statistics, median handling and greedy strategy advice."""

from parser import parse_pid, arity
from store import ACTIONS, score_of
from mutations import affordable
from ranking import ACTION_ORDER


def project_delta(action, amount):
    """Exact score delta for a candidate action bundle."""
    if action == "BUILD":
        return 200 * amount
    if action == "TRADE":
        return 7 * amount
    if action == "RECRUIT":
        return 94 * amount
    if action == "EXPAND":
        return 487 * amount
    return 0


def best_plan(player, cap):
    """Greedy best action: max delta, ties by action name ascending."""
    candidates = []
    for action in ACTION_ORDER:
        amount = min(affordable(player, action), cap)
        if amount < 0:
            amount = 0
        candidates.append((action, amount, project_delta(action, amount)))
    best = candidates[0]
    for action, amount, delta in candidates:
        if delta > best[2]:
            best = (action, amount, delta)
        elif delta == best[2] and action < best[0]:
            best = (action, amount, delta)
    return best


def median_value(values):
    """Floor median of an already ascending integer list."""
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def cmd_eval(game, tokens):
    """EVAL <pid> — score the player and recommend one best action."""
    if not game.ready:
        return ["ERR NO_INIT"]
    if not arity(tokens, 2):
        return ["ERR ARGS"]
    pid = parse_pid(tokens[1])
    if pid is None:
        return ["ERR ARGS"]
    player = game.find(pid)
    if player is None:
        return ["ERR NO_PLAYER"]
    action, amount, delta = best_plan(player, 5)
    return ["EVAL %s %d %s %d %d" % (pid, score_of(player), action, amount, delta)]


def cmd_stats(game, tokens):
    """STATS — totals, integer mean/median and lifetime operation counters."""
    if not game.ready:
        return ["ERR NO_INIT"]
    scores = []
    total = 0
    for player in game.players:
        value = score_of(player)
        scores.append(value)
        total += value
    scores.sort()
    count = len(scores)
    mean = total // count if count else 0
    median = median_value(scores)
    high = scores[-1] if count else 0
    low = scores[0] if count else 0
    lines = ["STATS %d %d %d %d %d %d" % (count, total, mean, median, high, low)]
    for action in ACTIONS:
        lines.append("ACT %s %d" % (action, game.action_counts[action]))
    lines.append("OPS %d %d %d" % (game.moves, game.undos, game.sets))
    return lines
