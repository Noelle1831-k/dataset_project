"""Predicate filtering, multi-key ordering, and top-K leaderboards."""
from domain import DomainError, TEAMS, STATUSES, WEAPONS
from lexer import decode_int, decode_text, ensure_args


def _validate_player_filters(args, allowed):
    ensure_args(args, allowed)
    team = decode_text(args, "team")
    weapon = decode_text(args, "weapon")
    if team is not None and team not in TEAMS:
        raise DomainError("ARG")
    if weapon is not None and weapon not in WEAPONS:
        raise DomainError("ARG")
    return team, weapon


def _filter_key(player, radius, order):
    if order == "score":
        return (-player.score(radius), player.id)
    if order == "hp":
        return (-player.hp, player.id)
    return (player.id,)


def _top_key(player, radius, order):
    if order == "kills":
        return (-player.kills, -player.score(radius), player.id)
    if order == "hp":
        return (-player.hp, -player.armor, player.id)
    return (-player.score(radius), -player.kills, player.id)


def filter_players(registry, args, radius):
    """Apply field predicates and return a deterministic limited page."""
    allowed = {"mode", "team", "weapon", "status", "minhp", "maxhp", "sort", "limit"}
    team, weapon = _validate_player_filters(args, allowed)
    status = decode_text(args, "status", "alive")
    if status not in STATUSES:
        raise DomainError("ARG")
    minhp = decode_int(args, "minhp", 0)
    maxhp = decode_int(args, "maxhp", 150)
    sort = decode_text(args, "sort", "id")
    limit = decode_int(args, "limit", 10)
    if not 0 <= minhp <= 150 or not 0 <= maxhp <= 150 or minhp > maxhp:
        raise DomainError("ARG")
    if sort not in {"id", "score", "hp"} or not 1 <= limit <= 100:
        raise DomainError("ARG")
    rows = []
    for player in registry.all_sorted():
        if team is not None and player.team != team:
            continue
        if weapon is not None and player.weapon != weapon:
            continue
        if status != "all" and player.status() != status:
            continue
        if not minhp <= player.hp <= maxhp:
            continue
        rows.append(player)
    rows.sort(key=lambda player: _filter_key(player, radius, sort))
    return rows[:limit]


def top_players(registry, args, radius):
    """Return the highest-ranked living or all combatants."""
    allowed = {"mode", "top", "sort", "status", "team", "weapon"}
    team, weapon = _validate_player_filters(args, allowed)
    top = decode_int(args, "top", 3)
    sort = decode_text(args, "sort", "score")
    status = decode_text(args, "status", "alive")
    if not 1 <= top <= 20 or sort not in {"score", "kills", "hp"}:
        raise DomainError("ARG")
    if status not in {"alive", "all"}:
        raise DomainError("ARG")
    rows = []
    for player in registry.all_sorted():
        if status == "alive" and player.hp <= 0:
            continue
        if team is not None and player.team != team:
            continue
        if weapon is not None and player.weapon != weapon:
            continue
        rows.append(player)
    rows.sort(key=lambda player: _top_key(player, radius, sort))
    return rows[:top]
