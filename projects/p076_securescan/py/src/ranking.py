from analytics import score_of
from parser import parse_int


def ranked_assets(store, limit):
    ordered = sorted(store.assets.values(), key=lambda asset: (-score_of(asset), asset.asset_id))
    chosen = []
    index = 0
    while index < len(ordered) and index < limit:
        chosen.append(ordered[index])
        index += 1
    return chosen


def report_top(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    limit = parse_int(args[0], 0, 1000)
    if limit is None:
        return ["ERR ARG"]
    chosen = ranked_assets(store, limit)
    lines = ["TOP " + str(len(chosen))]
    position = 1
    for asset in chosen:
        lines.append(
            "RANK "
            + str(position)
            + " "
            + str(asset.asset_id)
            + " "
            + asset.name
            + " "
            + str(score_of(asset))
            + " "
            + str(asset.risk)
            + " "
            + str(asset.findings)
        )
        position += 1
    return lines


def best_asset_id(store):
    chosen = ranked_assets(store, 1)
    if len(chosen) == 0:
        return -1
    return chosen[0].asset_id
