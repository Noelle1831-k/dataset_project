"""Aggregate statistics and world introspection formatting."""


def total_heat(nodes):
    total = 0
    for node in nodes:
        total += node.heat
    return total


def total_crimes(nodes):
    total = 0
    for node in nodes:
        total += node.crimes
    return total


def total_crew(nodes):
    count = 0
    for node in nodes:
        count += node.crew
    return count


def mean_of(total, count):
    if count <= 0:
        return 0
    return total // count


def median_heat(nodes):
    """Lower-median for odd counts, floor mean of middles for even counts."""
    if len(nodes) == 0:
        return 0
    values = []
    for node in nodes:
        values.append(node.heat)
    values.sort()
    mid = len(values) // 2
    if len(values) % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def max_level(nodes):
    best = 0
    for node in nodes:
        if node.level > best:
            best = node.level
    return best


def stats(world):
    nodes = world.ordered()
    heat = total_heat(nodes)
    crimes = total_crimes(nodes)
    crew = total_crew(nodes)
    return "STATS %d %d %d %d %d %d %d" % (
        len(nodes), heat, crimes, crew,
        mean_of(heat, len(nodes)), median_heat(nodes), max_level(nodes))


def state(world, history):
    return "STATE %d %d %d %d %d" % (
        world.size(), world.capacity, world.heat_limit,
        history.depth(), world.tick)
