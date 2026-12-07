"""State transitions: initialisation, claims, movement/combat and tick growth."""

from parser import clamp, parse_int, valid_empire_name
import history
from store import MAX_EMPIRES, MAX_TERRITORIES, MAX_TROOPS, NEUTRAL, adjacent


def init(game, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    count = parse_int(args[0])
    if count is None:
        return ["ERR ARG"]
    if count < 1 or count > MAX_TERRITORIES:
        return ["ERR RANGE"]
    game.reset(count)
    history.clear(game)
    return ["OK INIT %d" % count]


def claim(game, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    name = args[0]
    if not valid_empire_name(name):
        return ["ERR ARG"]
    tid = parse_int(args[1])
    troops = parse_int(args[2])
    if tid is None or troops is None:
        return ["ERR ARG"]
    if not game.ready:
        return ["ERR INIT"]
    if tid < 1 or tid > game.count:
        return ["ERR TERR"]
    if troops < 1 or troops > 99:
        return ["ERR RANGE"]
    terr = game.territories[tid - 1]
    if terr.terrain == 4:
        return ["ERR TERRAIN"]
    if terr.owner != NEUTRAL:
        return ["ERR OWNED"]
    idx = game.find_empire(name)
    gold = game.empires[idx].gold if idx >= 0 else 20
    cost = troops + 2 * terr.defense
    if gold < cost:
        return ["ERR GOLD"]
    if idx < 0:
        if len(game.empires) >= MAX_EMPIRES:
            return ["ERR RANGE"]
        idx = game.create_empire(name)
    history.push(game)
    game.empires[idx].gold -= cost
    terr.owner = idx
    terr.troops = troops
    return ["OK CLAIM %s T%d cost=%d gold=%d troops=%d"
            % (name, tid, cost, game.empires[idx].gold, troops)]


def move(game, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    name = args[0]
    if not valid_empire_name(name):
        return ["ERR ARG"]
    src_id = parse_int(args[1])
    dst_id = parse_int(args[2])
    troops = parse_int(args[3])
    if src_id is None or dst_id is None or troops is None:
        return ["ERR ARG"]
    if not game.ready:
        return ["ERR INIT"]
    idx = game.find_empire(name)
    if idx < 0:
        return ["ERR EMPIRE"]
    if src_id < 1 or src_id > game.count or dst_id < 1 or dst_id > game.count:
        return ["ERR TERR"]
    src = game.territories[src_id - 1]
    dst = game.territories[dst_id - 1]
    if src.owner != idx:
        return ["ERR OWNER"]
    if troops < 1 or troops > src.troops:
        return ["ERR TROOPS"]
    if src_id == dst_id or not adjacent(game, src_id, dst_id):
        return ["ERR ADJ"]
    if dst.terrain == 4:
        return ["ERR TERRAIN"]
    history.push(game)
    src.troops -= troops
    if dst.owner == NEUTRAL:
        dst.owner = idx
        dst.troops = troops
        return ["OK MOVE %s T%d T%d kind=OCCUPY troops=%d" % (name, src_id, dst_id, troops)]
    if dst.owner == idx:
        dst.troops = clamp(dst.troops + troops, 0, MAX_TROOPS)
        return ["OK MOVE %s T%d T%d kind=REINFORCE troops=%d" % (name, src_id, dst_id, troops)]
    defense = dst.troops + 2 * dst.defense
    if troops > defense:
        survivors = troops - defense
        dst.owner = idx
        dst.troops = clamp(survivors, 1, MAX_TROOPS)
        return ["OK COMBAT %s T%d T%d result=WIN survivors=%d"
                % (name, src_id, dst_id, dst.troops)]
    dst.troops = max(1, dst.troops - troops // 2)
    return ["OK COMBAT %s T%d T%d result=LOSE defender=%d" % (name, src_id, dst_id, dst.troops)]


def tick(game, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    turns = parse_int(args[0])
    if turns is None:
        return ["ERR ARG"]
    if not game.ready:
        return ["ERR INIT"]
    if turns < 1 or turns > 500:
        return ["ERR RANGE"]
    for _ in range(turns):
        history.push(game)
        game.tick += 1
        for idx in range(len(game.empires)):
            emp = game.empires[idx]
            owned = [terr for terr in game.territories if terr.owner == idx]
            income = 0
            for terr in owned:
                income += terr.income
            emp.gold += income
            for terr in owned:
                growth = 1 + terr.income // 3
                terr.troops = clamp(terr.troops + growth, 0, MAX_TROOPS)
    return ["OK TICK turns=%d tick=%d" % (turns, game.tick)]


def undo(game, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    steps = parse_int(args[0])
    if steps is None:
        return ["ERR ARG"]
    if not game.ready:
        return ["ERR INIT"]
    if steps < 1 or steps > 500:
        return ["ERR RANGE"]
    if not history.undo(game, steps):
        return ["ERR UNDO"]
    return ["OK UNDO steps=%d tick=%d" % (steps, game.tick)]
