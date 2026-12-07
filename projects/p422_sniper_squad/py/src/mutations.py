"""State transitions: INIT, SPAWN and SHOT with invariant checks."""

from parser import parse_int, parse_name, in_range
from store import RIFLES, MAX_CAP, make_target, rifle_index
import history as hist

HIT_THRESHOLD = 55
KILL_BONUS = 100


def cmd_init(game, toks):
    if game.ready:
        return ["ERR ALREADY_INIT"]
    if len(toks) != 4:
        return ["ERR BAD_ARGS"]
    name = parse_name(toks[1])
    if name is None:
        return ["ERR BAD_ARGS"]
    capacity = parse_int(toks[2])
    if not in_range(capacity, 1, MAX_CAP):
        return ["ERR RANGE"]
    xp = parse_int(toks[3])
    if not in_range(xp, 0, 100000):
        return ["ERR RANGE"]
    game.ready = True
    game.mission = name
    game.capacity = capacity
    game.base_xp = xp
    return ["OK INIT %s cap=%d xp=%d" % (name, capacity, xp)]


def cmd_spawn(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 6:
        return ["ERR BAD_ARGS"]
    tid = parse_int(toks[1])
    if not in_range(tid, 1, 1000000):
        return ["ERR BAD_ID"]
    name = parse_name(toks[2])
    if name is None:
        return ["ERR BAD_ARGS"]
    dist = parse_int(toks[3])
    if not in_range(dist, 1, 5000):
        return ["ERR RANGE"]
    priority = parse_int(toks[4])
    if not in_range(priority, 1, 5):
        return ["ERR RANGE"]
    hp = parse_int(toks[5])
    if not in_range(hp, 1, 500):
        return ["ERR RANGE"]
    if game.find(tid) is not None:
        return ["ERR DUP_ID"]
    if game.is_full():
        return ["ERR CAPACITY"]
    game.add(make_target(tid, name, dist, priority, hp))
    hist.push_spawn(game, tid)
    return ["OK SPAWN %d" % tid]


def shot_score(dist, priority, acc, rng, wind):
    range_pen = 0
    if dist > rng:
        range_pen = ((dist - rng) // 50) * 6
    wind_pen = abs(wind) * 2
    return acc - range_pen - wind_pen + priority * 4


def cmd_shot(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 4:
        return ["ERR BAD_ARGS"]
    tid = parse_int(toks[1])
    if not in_range(tid, 1, 1000000):
        return ["ERR BAD_ID"]
    target = game.find(tid)
    if target is None:
        return ["ERR NO_TARGET"]
    ridx = rifle_index(toks[2])
    if ridx < 0:
        return ["ERR BAD_RIFLE"]
    wind = parse_int(toks[3])
    if wind is None:
        return ["ERR BAD_ARGS"]
    if not in_range(wind, -20, 20):
        return ["ERR RANGE"]
    if target["hp"] <= 0:
        return ["ERR DEAD_TARGET"]
    rifle = RIFLES[ridx]
    hit_score = shot_score(target["dist"], target["priority"], rifle[1], rifle[3], wind)
    hist.push_shot(game, target)
    game.shots += 1
    target["shots"] += 1
    if hit_score < HIT_THRESHOLD:
        return ["MISS %d score=%d" % (tid, target["score"])]
    game.hits += 1
    target["hits"] += 1
    dmg = rifle[2] + hit_score // 10
    target["hp"] -= dmg
    killed = False
    if target["hp"] <= 0:
        target["hp"] = 0
        killed = True
        target["score"] += hit_score + KILL_BONUS
        game.score += hit_score + KILL_BONUS
    else:
        target["score"] += hit_score
        game.score += hit_score
    if killed:
        return ["KILL %d dmg=%d score=%d bonus=%d" % (tid, dmg, target["score"], KILL_BONUS)]
    return ["HIT %d dmg=%d hp=%d score=%d" % (tid, dmg, target["hp"], target["score"])]
