from ranking import sort_descending


def item_lines(items):
    lines = []
    for item in items:
        lines.append("ITEM " + item.ident + " " + str(item.value))
    return lines


def metric_items(store, metric):
    raw_items = store.for_metric(metric)
    ordered = sort_descending(raw_items)
    return ordered


def cmd_list(store, metric):
    items = metric_items(store, metric)
    lines = ["LIST " + str(len(items))]
    lines.extend(item_lines(items))
    return lines


def cmd_rank(store, metric, count):
    items = metric_items(store, metric)
    chosen = items[:count]
    lines = ["RANK " + str(len(chosen))]
    lines.extend(item_lines(chosen))
    return lines
