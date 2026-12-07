import store as st


def int_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def fold_totals(store):
    hp_sum = 0
    stam_sum = 0
    atk_sum = 0
    alive = 0
    for nid in store.ninjas:
        ninja = store.ninjas[nid]
        hp_sum += ninja.hp
        stam_sum += ninja.stamina
        atk_sum += ninja.atk
        if ninja.hp > 0:
            alive += 1
    return hp_sum, stam_sum, atk_sum, alive


def handle_stats(store, hist):
    hp_sum, stam_sum, atk_sum, alive = fold_totals(store)
    count = store.count()
    avg_hp = int_mean(hp_sum, count)
    line = "STATS ninjas=%d alive=%d hp_sum=%d stam_sum=%d atk_sum=%d" % (
        count, alive, hp_sum, stam_sum, atk_sum)
    line += " duels=%d history=%d strikes=%d dmg_sum=%d avg_hp=%d" % (
        store.duels, hist.depth(), store.strikes, store.dmg_sum, avg_hp)
    return line
