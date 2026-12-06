from parser import parse_type_or_all


def median_value(amounts):
    count = len(amounts)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return amounts[middle]
    return (amounts[middle - 1] + amounts[middle]) // 2


def stats_documents(store, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    dtype = parse_type_or_all(args[0])
    if dtype is None:
        return "ERR ARG"
    amounts = []
    active = 0
    expired = 0
    total = 0
    for doc in store.docs:
        if dtype != "ALL" and doc.dtype != dtype:
            continue
        amounts.append(doc.amount)
        total += doc.amount
        if doc.status() == "ACTIVE":
            active += 1
        else:
            expired += 1
    count = len(amounts)
    if count == 0:
        return "STATS 0 0 0 0 0 0 0 0"
    amounts.sort()
    mean = total // count
    median = median_value(amounts)
    largest = amounts[-1]
    smallest = amounts[0]
    return "STATS %d %d %d %d %d %d %d %d" % (
        count, total, mean, median, active, expired, largest, smallest
    )
