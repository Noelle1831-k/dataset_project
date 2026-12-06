"""Predicate matching, overlap scans and pair aggregation over the roster."""

from ranking import score_of


def overlap_of(first, second):
    left = first.start if first.start > second.start else second.start
    right = first.end if first.end < second.end else second.end
    if right <= left:
        return 0
    return right - left


def skill_gap(first, second):
    gap = first.skill - second.skill
    if gap < 0:
        gap = -gap
    return gap


def build_candidates(store, target):
    """Collect compatible partners of the target with their integer match score."""
    rows = []
    for player in store.players:
        if player.pid == target.pid:
            continue
        if player.sport != target.sport:
            continue
        overlap = overlap_of(target, player)
        if overlap <= 0:
            continue
        gap = skill_gap(target, player)
        score = score_of(overlap, gap)
        rows.append({"pid": player.pid, "overlap": overlap,
                     "gap": gap, "score": score})
    return rows


def compatible_pair_count(store):
    total = 0
    players = store.players
    for i in range(len(players) - 1):
        for j in range(i + 1, len(players)):
            if players[i].sport != players[j].sport:
                continue
            if overlap_of(players[i], players[j]) > 0:
                total += 1
    return total


def players_with_games(store):
    count = 0
    for player in store.players:
        if player.games > 0:
            count += 1
    return count
