"""Integer aggregate statistics and report formatting."""


def hit_rate_bp(hits, shots):
    if shots <= 0:
        return 0
    return (hits * 10000) // shots


def median_score(scores):
    if len(scores) == 0:
        return 0
    ordered = sorted(scores)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    total = ordered[mid - 1] + ordered[mid]
    return total // 2


def best_target(targets):
    best = None
    for target in targets:
        if best is None:
            best = target
            continue
        if target["score"] > best["score"]:
            best = target
        elif target["score"] == best["score"] and target["id"] < best["id"]:
            best = target
    if best is None:
        return 0
    return best["id"]


def build_stats(game):
    total = len(game.targets)
    scores = [row["score"] for row in game.targets]
    total_score = 0
    for value in scores:
        total_score += value
    avg = 0
    if total > 0:
        avg = total_score // total
    xp = game.base_xp + game.score // 10
    lines = [
        "TARGETS %d" % total,
        "ACTIVE %d" % game.alive(),
        "KILLED %d" % game.killed(),
        "SHOTS %d" % game.shots,
        "HITS %d" % game.hits,
        "HITRATE %d" % hit_rate_bp(game.hits, game.shots),
        "SCORE %d" % game.score,
        "AVG %d" % avg,
        "MEDIAN %d" % median_score(scores),
        "BEST %d" % best_target(game.targets),
        "XP %d" % xp,
    ]
    return lines


def cmd_stats(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 1:
        return ["ERR BAD_ARGS"]
    return build_stats(game)
