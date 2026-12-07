"""Multi-key top-K ranking of revealed, uncollected treasures."""


def comes_before(state, left, right, treasures):
    first = treasures[left]
    second = treasures[right]
    if first["value"] != second["value"]:
        return first["value"] > second["value"]
    if first["weight"] != second["weight"]:
        return first["weight"] < second["weight"]
    return first["id"] < second["id"]


def ordered_eligible(state, treasures):
    ordered = []
    for index in range(len(treasures)):
        if not state["revealed"][index] or state["collected"][index]:
            continue
        position = len(ordered)
        for scan in range(len(ordered)):
            if comes_before(state, index, ordered[scan], treasures):
                position = scan
                break
        ordered.insert(position, index)
    return ordered


def rank_command(state, limit, treasures):
    eligible = ordered_eligible(state, treasures)
    shown = min(limit, len(eligible))
    print("RANK %d" % shown)
    for position in range(shown):
        item = treasures[eligible[position]]
        print("%d %s %d %d %s" % (
            position + 1, item["id"], item["value"],
            item["weight"], item["site"]))
