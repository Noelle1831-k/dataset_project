"""Deterministic composite index and multi-key top-K ranking."""

import parser
import query


def composite_of(entry):
    """Integer composite index: volume, auxiliary stat and pace."""
    den = entry.minutes if entry.minutes > 0 else 1
    pace = (entry.score * 600) // den
    return entry.score * 100 + entry.stat * 10 + pace


def order_key(entry):
    """Composite descending, then minutes ascending, then sid ascending."""
    return (-composite_of(entry), entry.minutes, entry.sid)


def sort_candidates(candidates):
    """Stable ordering delegated to a single explicit key tuple."""
    return sorted(candidates, key=order_key)


def parse_rank_args(tokens):
    """Accept RANK sport k or RANK sport game k."""
    if len(tokens) == 3:
        game = None
        rank_k = parser.parse_bounded(tokens[2], parser.MIN_RANK, parser.MAX_RANK)
    elif len(tokens) == 4:
        game = parser.parse_word(tokens[2], "ERR GAME", 12, True)
        rank_k = parser.parse_bounded(tokens[3], parser.MIN_RANK, parser.MAX_RANK)
    else:
        raise parser.CommandError("ERR SYNTAX")
    return game, rank_k


def rank_command(tracker, tokens):
    """Render the ranked leaderboard for a sport (optionally one game)."""
    sport = parser.parse_word(tokens[1], "ERR SPORT", 12, False)
    game, rank_k = parse_rank_args(tokens)

    candidates = query.select_game(tracker, sport, game)
    ordered = sort_candidates(candidates)
    shown = rank_k
    if shown > len(ordered):
        shown = len(ordered)
    label = game if game is not None else "*"

    lines = ["RANK %s %s k=%d n=%d" % (sport, label, rank_k, shown)]
    pos = 0
    while pos < shown:
        entry = ordered[pos]
        lines.append("%d %d %s %d" % (pos + 1, entry.sid, entry.game,
                                      composite_of(entry)))
        pos += 1
    return lines
