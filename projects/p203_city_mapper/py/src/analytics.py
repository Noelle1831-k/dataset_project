"""Integer aggregate statistics per transport mode and overall."""

from parser import MODES


def mode_stats(store, mode):
    legs = store.by_mode(mode)
    count = len(legs)
    sum_dist = sum(leg.dist for leg in legs)
    sum_dur = sum(leg.dur for leg in legs)
    mean_dur = sum_dur // count if count > 0 else 0
    durations = sorted(leg.dur for leg in legs)
    median_dur = durations[count // 2] if count > 0 else 0
    label = MODES[mode]
    return "S %s %d %d %d %d %d" % (label, count, sum_dist, sum_dur, mean_dur, median_dur)


def stats(store):
    lines = []
    total_count = 0
    total_dist = 0
    total_dur = 0
    for mode in range(len(MODES)):
        lines.append(mode_stats(store, mode))
        for leg in store.by_mode(mode):
            total_count += 1
            total_dist += leg.dist
            total_dur += leg.dur
    lines.append("TOTAL %d %d %d" % (total_count, total_dist, total_dur))
    return lines
