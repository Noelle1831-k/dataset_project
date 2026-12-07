"""Best-first ranking with stable score and identifier tie-breaking."""

from parser import parse_rank


def rank_key(asset):
    return (-asset.score(), asset.id)


def rank_assets(store, args):
    parsed, error = parse_rank(args)
    if error is not None:
        return [error]
    kind, limit = parsed
    selected = []
    for asset in store.assets.values():
        if kind == "all" or asset.kind == kind:
            selected.append(asset)
    selected.sort(key=rank_key)
    shown = selected[:limit]
    lines = ["OK " + str(len(shown))]
    position = 1
    for asset in shown:
        lines.append("RANK %d %d %d" % (position, asset.id, asset.score()))
        position += 1
    return lines
