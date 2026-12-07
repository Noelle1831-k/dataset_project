import store


def build_stats(game):
    if not game.ready:
        return "ERR STATE"
    unexplored = game.count(store.STATUS_UNEXPLORED)
    cleared = game.count(store.STATUS_CLEARED)
    failed = game.count(store.STATUS_FAILED)
    loot = 0
    best_depth = 0
    for room in game.rooms:
        if room.status == store.STATUS_CLEARED:
            loot += room.reward + room.depth * 10
            if room.depth > best_depth:
                best_depth = room.depth
    average = loot // cleared if cleared > 0 else 0
    dead_flag = 1 if game.dead else 0
    return (
        "STATS rooms=" + str(len(game.rooms)) + " unexplored=" + str(unexplored)
        + " cleared=" + str(cleared) + " failed=" + str(failed)
        + " gold=" + str(game.gold) + " hp=" + str(game.hp)
        + " loot=" + str(loot) + " avg_reward=" + str(average)
        + " best_depth=" + str(best_depth) + " actions=" + str(len(game.history))
        + " dead=" + str(dead_flag)
    )
