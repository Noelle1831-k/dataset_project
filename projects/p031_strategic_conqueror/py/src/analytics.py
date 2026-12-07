from ranking import top_territories, strongest_owner


def totals(world):
    troops = 0
    gold = 0
    power = 0
    for tid in world.items:
        rec = world.items[tid]
        troops += rec["troops"]
        gold += rec["gold"]
        power += rec["power"]
    return (world.count(), len(world.owners()), troops, gold, power)


def do_stats(world):
    count, owners, troops, gold, power = totals(world)
    lines = []
    lines.append("STATS " + str(count) + " " + str(owners) + " " + str(troops) + " " + str(gold) + " " + str(power))
    tops = top_territories(world, 3)
    rank = 0
    for tid, rec in tops:
        rank += 1
        lines.append("TOP " + str(rank) + " " + tid + " " + str(rec["power"]))
    return lines


def average_power(world):
    count = world.count()
    if count == 0:
        return 0
    total = 0
    for tid in world.items:
        total += world.items[tid]["power"]
    return total // count


def report_owner(world, owner):
    owned = 0
    power = 0
    for tid in world.items:
        rec = world.items[tid]
        if rec["owner"] == owner:
            owned += 1
            power += rec["power"]
    best, best_total = strongest_owner(world)
    share = 0
    if best_total > 0:
        share = (power * 100) // best_total
    return (owned, power, share)
