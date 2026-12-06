"""Deterministic multi-key ranking with explicit tie-breaking."""


def rank_key(game):
    return (-game.points(), -game.goals, game.team, game.gid)


def compare(left, right):
    lp = left.points()
    rp = right.points()
    if lp != rp:
        return -1 if lp > rp else 1
    if left.goals != right.goals:
        return -1 if left.goals > right.goals else 1
    if left.team != right.team:
        return -1 if left.team < right.team else 1
    if left.gid != right.gid:
        return -1 if left.gid < right.gid else 1
    return 0


def sort_rows(rows):
    ordered = list(rows)
    ordered.sort(key=rank_key)
    return ordered


def top_k(rows, k):
    if k <= 0:
        return []
    source = sort_rows(rows)
    picked = []
    index = 0
    while index < len(source):
        if len(picked) >= k:
            break
        picked.append(source[index])
        index += 1
    return picked


def select_best(rows):
    best = None
    for game in rows:
        if best is None:
            best = game
            continue
        if compare(game, best) < 0:
            best = game
    return best


def rank_positions(rows, limit):
    ranked = top_k(rows, limit)
    out = []
    pos = 0
    for game in ranked:
        pos += 1
        out.append((pos, game))
    return out


def team_points(app):
    totals = {}
    for game in app.store.all_games():
        current = totals.get(game.team, 0)
        totals[game.team] = current + game.points()
    return totals


def leader(app):
    totals = team_points(app)
    best_name = None
    best_value = -1
    for name in sorted(totals.keys()):
        value = totals[name]
        if value > best_value:
            best_value = value
            best_name = name
    return best_name


def merge_sorted(left, right):
    """Stable two-way merge used by the streaming ranker."""
    merged = []
    i = 0
    j = 0
    while i < len(left) and j < len(right):
        if compare(left[i], right[j]) <= 0:
            merged.append(left[i])
            i += 1
        else:
            merged.append(right[j])
            j += 1
    while i < len(left):
        merged.append(left[i])
        i += 1
    while j < len(right):
        merged.append(right[j])
        j += 1
    return merged
