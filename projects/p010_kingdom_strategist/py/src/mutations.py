"""State transitions: construction, recruitment, ticks and battles."""

import history
import query
import store

TERRAIN_MOD = (
    (10000, 11000, 10500),
    (10000, 10500, 11500),
    (10000, 8000, 7000),
    (10000, 7000, 6000),
)


def do_build(app, building, count):
    """Construct buildings after limit and resource validation."""
    player = app.kingdoms[0]
    if query.total_buildings(player) + count > 150:
        return "LIMIT"
    costs = store.BUILD_COST[building]
    if not query.can_afford(player, costs, count):
        return "RESOURCES"
    history.snapshot(app)
    query.pay(player, costs, count)
    player.buildings[building] += count
    return None


def do_train(app, unit, count):
    """Recruit units within barracks capacity and budget."""
    player = app.kingdoms[0]
    if store.army_total(player) + count > query.unit_capacity(player):
        return "CAPACITY"
    costs = store.UNIT_COST[unit]
    if not query.can_afford(player, costs, count):
        return "RESOURCES"
    history.snapshot(app)
    query.pay(player, costs, count)
    player.army[unit] += count
    return None


def do_turn(app, ticks):
    """Advance production, food upkeep and AI growth."""
    history.snapshot(app)
    player = app.kingdoms[0]
    for _ in range(ticks):
        player.gold += 3 + player.buildings[2] * 8
        player.food += 5 + player.buildings[0] * 6
        player.wood += 2 + player.lands * 3
        player.stone += 1 + player.buildings[3] * 4
        upkeep = (store.army_total(player) + 9) // 10
        if player.food >= upkeep:
            player.food -= upkeep
        else:
            player.food = 0
            for index in range(4):
                player.army[index] -= player.army[index] // 20
        for index in range(1, 6):
            rival = app.kingdoms[index]
            if not rival.vassal:
                rival.gold += 2 + index
                rival.army[0] += 1
        app.tick += 1
    return None


def battle_powers(player, target, unit, count):
    """Return attacker and defender power with terrain and walls."""
    mod = TERRAIN_MOD[unit][target.terrain]
    attacker = count * store.UNIT_ATK[unit] * mod // 10000
    defender_points = store.army_points(target)
    defender = defender_points * (10000 + target.buildings[4] * 400) // 10000
    return attacker, defender


def do_march(app, kid, unit, count):
    """Resolve one deterministic battle and mutate both kingdoms."""
    player = app.kingdoms[0]
    target = query.find_target(app, kid)
    if target is None:
        return "TARGET"
    if count > query.unit_headcount(player, unit):
        return "TROOPS"
    attacker, defender = battle_powers(player, target, unit, count)
    den = attacker + defender
    if den <= 0:
        return "TARGET"
    history.snapshot(app)
    lost = count * defender // den
    defender_lost = 0
    for index in range(4):
        cut = target.army[index] * attacker // den
        target.army[index] -= cut
        defender_lost += cut
    player.army[unit] -= lost
    if attacker >= defender:
        result = "WIN"
        player.lands += target.lands
        target.lands = 0
        target.vassal = True
        target.army = [0, 0, 0, 0]
        loot_gold = target.gold // 2
        player.gold += loot_gold
        target.gold -= loot_gold
        loot_food = target.food // 2
        player.food += loot_food
        target.food -= loot_food
        loot_wood = target.wood // 2
        player.wood += loot_wood
        target.wood -= loot_wood
        loot_stone = target.stone // 2
        player.stone += loot_stone
        target.stone -= loot_stone
    else:
        result = "LOSE"
    return (result, lost, defender_lost, player.lands)
