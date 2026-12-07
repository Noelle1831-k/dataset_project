"""Integer-only aggregate analytics and the STATS report formatter."""

from parser import arity_ok
from ranking import leader_id


def lower_median(values):
    if not values:
        return 0
    keys = sorted(values)
    return keys[(len(keys) - 1) // 2]


def mean_of(total, count):
    if count <= 0:
        return 0
    return total // count


def finished_count(state):
    count = 0
    for vid in state.vehicles:
        if state.vehicles[vid].status == "FINISHED":
            count += 1
    return count


def apply_stats(state, args):
    if not arity_ok(args, 0):
        return "ERR ARGS"
    count = len(state.vehicles)
    sum_pos = 0
    sum_speed = 0
    sum_energy = 0
    positions = []
    for vid in state.ids():
        veh = state.find(vid)
        sum_pos += veh.pos
        sum_speed += veh.speed
        sum_energy += veh.energy
        positions.append(veh.pos)
    mean_speed = mean_of(sum_speed, count)
    median_pos = lower_median(positions)
    return "STATS %d %d %d %d %s %d %d %d %d" % (
        count, sum_pos, mean_speed, median_pos, leader_id(state),
        finished_count(state), sum_energy, len(state.hazards), state.tick)
