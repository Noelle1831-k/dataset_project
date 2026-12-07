from parser import MAX_ID, MIN_ID, parse_int, valid_kind
from analytics import score_of


def report_range(store, args):
    if len(args) != 3:
        return ["ERR ARG"]
    minimum = parse_int(args[1], 0, 100)
    maximum = parse_int(args[2], 0, 100)
    if minimum is None or maximum is None or minimum > maximum or not valid_kind(args[0]):
        return ["ERR ARG"]
    selected = []
    for asset in store.assets.values():
        if asset.kind == args[0] and asset.risk >= minimum and asset.risk <= maximum:
            selected.append(asset)
    selected.sort(key=lambda item: item.asset_id)
    lines = ["RANGE " + str(len(selected))]
    for asset in selected:
        lines.append(
            "ITEM "
            + str(asset.asset_id)
            + " "
            + asset.name
            + " "
            + asset.kind
            + " "
            + str(asset.risk)
            + " "
            + str(score_of(asset))
        )
    return lines


def matching_ids(store, kind, minimum, maximum):
    result = []
    for asset in store.assets.values():
        if asset.kind == kind and minimum <= asset.risk <= maximum:
            result.append(asset.asset_id)
    result.sort()
    return result


def largest_finding(store):
    chosen = None
    for asset in store.assets.values():
        if chosen is None or asset.findings > chosen.findings:
            chosen = asset
        elif asset.findings == chosen.findings and asset.asset_id < chosen.asset_id:
            chosen = asset
    if chosen is None:
        return None
    return parse_int(str(chosen.asset_id), MIN_ID, MAX_ID)
