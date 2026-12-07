"""Predicate filtering, multi-key target sorting and top-K selection."""
from domain import ZONES
from lexer import LexError, literal, parse_int, require_keys


def filter_targets(repository, args):
    """Filter monster records and return a headed canonical listing."""
    require_keys(args, (), ("zone", "min_threat", "sort", "limit"))
    zone = literal(args["zone"], ZONES) if "zone" in args else None
    minimum = parse_int(args["min_threat"], 0, 1000) if "min_threat" in args else 0
    order = literal(args["sort"], ("threat", "reward", "id")) if "sort" in args else "id"
    limit = parse_int(args["limit"], 1, 10) if "limit" in args else 10
    targets = []
    for monster in repository.all_monsters():
        if zone is not None and monster["zone"] != zone:
            continue
        if monster["threat"] < minimum:
            continue
        targets.append(monster)
    if order == "threat":
        targets.sort(key=lambda item: (item["threat"], -item["reward"], item["id"]))
    elif order == "reward":
        targets.sort(key=lambda item: (-item["reward"], item["threat"], item["id"]))
    else:
        targets.sort(key=lambda item: item["id"])
    shown = targets[:limit]
    lines = [f"FILTER count={len(shown)}"]
    for monster in shown:
        lines.append(
            f"{monster['id']} zone={monster['zone']} "
            f"threat={monster['threat']} reward={monster['reward']}"
        )
    return lines


def leaderboard(repository, args):
    """Rank hunters by score, then hunts, then ascending identifier."""
    require_keys(args, (), ("top",))
    top = parse_int(args["top"], 1, 10) if "top" in args else 5
    hunters = sorted(
        repository.all_hunters(),
        key=lambda hunter: (-hunter["score"], -hunter["hunts"], hunter["id"]),
    )
    shown = hunters[:top]
    lines = [f"LEADERBOARD count={len(shown)}"]
    for position, hunter in enumerate(shown, start=1):
        lines.append(
            f"{position} {hunter['id']} score={hunter['score']} "
            f"hunts={hunter['hunts']} rank={hunter['rank']}"
        )
    return lines


def validate_top(args):
    """Expose the optional top decoder for table-driven router use."""
    if "top" not in args:
        return 5
    return parse_int(args["top"], 1, 10) if args else 0
