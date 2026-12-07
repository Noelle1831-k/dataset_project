"""Size-range filtering and deterministic listing output."""

import ranking


def scan_range(store, minimum, maximum):
    selected = []
    for item in store.all():
        if item["size"] < minimum:
            continue
        if item["size"] > maximum:
            continue
        selected.append(item)
    return ranking.sort_files(selected)


def format_list(store, minimum, maximum):
    selected = scan_range(store, minimum, maximum)
    total = 0
    for item in selected:
        total += item["size"]
    lines = ["FILES %d bytes=%d" % (len(selected), total)]
    for item in selected:
        lines.append(
            "FILE %d %s %d %s %s"
            % (item["id"], item["name"], item["size"], item["hash"], item["dir"])
        )
    return lines
