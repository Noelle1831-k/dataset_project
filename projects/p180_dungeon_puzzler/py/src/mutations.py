"""State transitions for INIT, ADD, HINT, SOLVE and MOVE."""

import parser


def _need_ready(store):
    """Reject any gameplay command issued before INIT."""
    if not store.ready:
        return ["ERR INIT"]
    return None


def do_init(store, hist, tok):
    """Reset the dungeon, validating the room count and starting gold."""
    if not parser.arity(tok, 3):
        return ["ERR ARG"]
    ok, rooms = parser.to_int_range(tok[1], 1, 40)
    if not ok:
        return ["ERR RANGE"]
    ok, gold = parser.to_int_range(tok[2], 0, 100000)
    if not ok:
        return ["ERR RANGE"]
    store.reset(rooms, gold)
    hist.clear()
    return ["OK INIT " + str(rooms) + " " + str(gold)]


def do_add(store, hist, tok):
    """Create a puzzle in a room after validating every argument."""
    guard = _need_ready(store)
    if guard is not None:
        return guard
    if not parser.arity(tok, 5):
        return ["ERR ARG"]
    ok, room = parser.parse_room(tok[1], store.rooms)
    if not ok:
        return ["ERR RANGE"]
    if not parser.is_kind(tok[2]):
        return ["ERR KIND"]
    ok, diff = parser.to_int_range(tok[3], 1, 100)
    if not ok:
        return ["ERR RANGE"]
    ok, reward = parser.to_int_range(tok[4], 0, 5000)
    if not ok:
        return ["ERR RANGE"]
    hist.push("ADD", store.snapshot())
    pid = store.add(room, tok[2], diff, reward)
    return ["OK ADD " + str(pid)]


def do_hint(store, hist, tok):
    """Spend five gold to reveal one hint for an unsolved puzzle."""
    guard = _need_ready(store)
    if guard is not None:
        return guard
    if not parser.arity(tok, 2):
        return ["ERR ARG"]
    ok, pid = parser.to_int(tok[1])
    if not ok or pid < 1:
        return ["ERR ARG"]
    puzzle = store.find(pid)
    if puzzle is None:
        return ["ERR ID"]
    if puzzle.solved == 1:
        return ["ERR SOLVED"]
    if puzzle.hints >= 3:
        return ["ERR HINTS"]
    if store.gold < 5:
        return ["ERR GOLD"]
    hist.push("HINT", store.snapshot())
    puzzle.hints += 1
    store.gold -= 5
    return ["OK HINT " + str(pid) + " " + str(puzzle.hints) + " " + str(store.gold)]


def do_solve(store, hist, tok):
    """Solve a local puzzle: pay the hint fee, then bank the reward."""
    guard = _need_ready(store)
    if guard is not None:
        return guard
    if not parser.arity(tok, 2):
        return ["ERR ARG"]
    ok, pid = parser.to_int(tok[1])
    if not ok or pid < 1:
        return ["ERR ARG"]
    puzzle = store.find(pid)
    if puzzle is None:
        return ["ERR ID"]
    if puzzle.solved == 1:
        return ["ERR SOLVED"]
    if puzzle.room != store.room:
        return ["ERR ROOM"]
    cost = puzzle.difficulty // 2 + puzzle.hints * 3
    if store.gold < cost:
        return ["ERR GOLD"]
    gain = (puzzle.reward * 100 + puzzle.difficulty * 5) // (puzzle.difficulty + puzzle.hints * 2 + 1)
    hist.push("SOLVE", store.snapshot())
    puzzle.solved = 1
    store.gold = store.gold - cost + puzzle.reward
    store.score += gain
    return ["OK SOLVE " + str(pid) + " " + str(gain) + " " + str(store.gold)]


def do_move(store, hist, tok):
    """Travel between rooms, paying two gold per room crossed."""
    guard = _need_ready(store)
    if guard is not None:
        return guard
    if not parser.arity(tok, 2):
        return ["ERR ARG"]
    ok, target = parser.parse_room(tok[1], store.rooms)
    if not ok:
        return ["ERR RANGE"]
    if target == store.room:
        return ["ERR SAME"]
    distance = target - store.room
    if distance < 0:
        distance = -distance
    cost = distance * 2
    if store.gold < cost:
        return ["ERR GOLD"]
    hist.push("MOVE", store.snapshot())
    store.gold -= cost
    store.moves += 1
    store.room = target
    return ["OK MOVE " + str(target) + " " + str(cost) + " " + str(store.gold)]
