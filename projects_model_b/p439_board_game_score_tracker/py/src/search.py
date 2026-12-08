"""Predicate scans, multi-key ordering and top-K leaderboards."""

from lexer import LexError, decode_game, decode_limit, expect_arity, parse_int


def ranking_key(player):
    """Deterministic ordering: score descending, then name, then id."""
    return (-player.score, player.name, player.pid)


def filter_players(registry, tokens):
    """Scan one game for rows at or above a score floor."""
    expect_arity(tokens, 3, 3)
    game = decode_game(tokens[1])
    floor = parse_int(tokens[2], -10000, 10000, "min_score")
    rows = [p for p in registry.game_players(game) if p.score >= floor]
    rows.sort(key=ranking_key)
    lines = ["OK FILTER game=%s min_score=%d count=%d" % (game, floor, len(rows))]
    for player in rows:
        lines.append("ROW id=%d name=%s score=%d plays=%d" % (
            player.pid, player.name, player.score, player.plays))
    return lines


def leaderboard(registry, tokens):
    """Return the first K ranked rows of a game."""
    expect_arity(tokens, 3, 3)
    game = decode_game(tokens[1])
    depth = decode_limit(tokens[2], 1, 50, "k")
    rows = sorted(registry.game_players(game), key=ranking_key)
    rows = rows[:depth]
    lines = ["OK LEADERBOARD game=%s top=%d count=%d" % (game, depth, len(rows))]
    for pos, player in enumerate(rows, 1):
        lines.append("RANK pos=%d id=%d score=%d plays=%d" % (
            pos, player.pid, player.score, player.plays))
    return lines


def best_of(registry, game):
    """Return the top row of a game or None when the bucket is empty."""
    rows = registry.game_players(game)
    if not rows:
        return None
    return sorted(rows, key=ranking_key)[0]


def scan_range(registry, game, low, high):
    """Count rows whose score lies inside an inclusive numeric band."""
    count = 0
    for player in registry.game_players(game):
        if player.score < low or player.score > high:
            continue
        count += 1
    return count
