from parser import trunc_div


def mean_value(total, count):
    if count == 0:
        return 0
    return trunc_div(total, count)


def cmd_stats(store):
    count = store.size()
    if count == 0:
        return "ERR EMPTY"
    total = store.total()
    minimum = store.minimum()
    maximum = store.maximum()
    mean = mean_value(total, count)
    return "STATS count=" + str(count) + " sum=" + str(total) + " min=" + str(minimum) + " max=" + str(maximum) + " mean=" + str(mean)


def ordered_values(store):
    return sorted(store.values(), key=lambda pair: pair[1])


def spread(store):
    if store.size() == 0:
        return 0
    return store.maximum() - store.minimum()


def positive_count(store):
    count = 0
    for _, value in store.values():
        if value > 0:
            count += 1
    return count


def summary_line(store):
    if store.size() == 0:
        return "empty"
    return "n=" + str(store.size()) + " positive=" + str(positive_count(store)) + " spread=" + str(spread(store))
