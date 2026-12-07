"""State transitions: recruitment, deployment, tick resolution and combat."""

from parser import in_range, clamp
from store import MAX_GOLD, MAX_SUPPLY, MAX_ENEMY
import history


def recruit(world, n):
    if not in_range(n, 1, 10000):
        return "ERR RANGE"
    cost_gold = n * 5
    cost_supply = n * 2
    if cost_gold > world.gold:
        return "ERR GOLD"
    if cost_supply > world.supply:
        return "ERR SUPPLY"
    history.record(world)
    world.gold -= cost_gold
    world.supply -= cost_supply
    world.reserve += n
    return "OK RECRUIT %d %d %d %d" % (n, world.reserve, world.gold, world.supply)


def deploy(world, sid, troops):
    if not in_range(sid, 1, 5):
        return "ERR SECTOR"
    sec = world.sector(sid)
    if sec is None:
        return "ERR SECTOR"
    if not in_range(troops, 1, 10000):
        return "ERR RANGE"
    if troops > world.reserve:
        return "ERR RESERVE"
    history.record(world)
    sec["own"] = sec["own"] + troops
    world.reserve = world.reserve - troops
    return "OK DEPLOY %d %d %d %d" % (sid, troops, sec["own"], world.reserve)


def resolve_sector(sec):
    """Apply one deterministic attrition exchange inside a single sector."""
    if sec["own"] <= 0:
        if sec["enemy"] > 0:
            sec["enemy"] = clamp(sec["enemy"] + 4, 0, MAX_ENEMY)
        return
    if sec["enemy"] <= 0:
        return
    loss_own = (sec["enemy"] + 3) // 4
    loss_enemy = (sec["own"] * 2 + 2) // 3
    if loss_own > sec["own"]:
        loss_own = sec["own"]
    if loss_enemy > sec["enemy"]:
        loss_enemy = sec["enemy"]
    sec["own"] = sec["own"] - loss_own
    sec["enemy"] = sec["enemy"] - loss_enemy


def apply_upkeep(world):
    need = (world.total_own() + 9) // 10
    if need > world.supply:
        world.supply = 0
        for sec in world.sectors:
            if sec["own"] > 0:
                sec["own"] = sec["own"] - 1
        return
    world.supply = world.supply - need


def step(world):
    if world.turn >= world.turn_limit:
        return "ERR NO_TURNS"
    history.record(world)
    world.turn = world.turn + 1
    for sec in world.sectors:
        resolve_sector(sec)
    apply_upkeep(world)
    income = world.controlled_count() * 15
    world.gold = clamp(world.gold + income, 0, MAX_GOLD)
    return "OK STEP %d %d %d %d %d %d" % (
        world.turn,
        world.controlled_count(),
        world.reserve,
        world.gold,
        world.supply,
        world.total_own(),
    )
