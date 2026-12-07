"""Mutable game transitions: swaps, cascades, painting and status."""

import history
import query
import store


def update_status(game):
    if game.cleared >= game.target:
        game.status = store.STATUS_WON
    elif game.moves_left <= 0:
        game.status = store.STATUS_OVER
    else:
        game.status = store.STATUS_READY


def _collapse_and_refill(game, marks):
    for idx in marks:
        game.board[idx] = -1
    for c in range(game.w):
        write = game.h - 1
        for r in range(game.h - 1, -1, -1):
            value = game.board[r * game.w + c]
            if value >= 0:
                game.board[write * game.w + c] = value
                write -= 1
        for r in range(write, -1, -1):
            game.board[r * game.w + c] = game.next_color()


def resolve_cascades(game):
    removed = 0
    gained = 0
    chain = 0
    while chain < 100:
        marks = query.mark_matches(game.board, game.w, game.h)
        if not marks:
            break
        chain += 1
        count = len(marks)
        removed += count
        gained += count * 100 * chain
        _collapse_and_refill(game, marks)
    if chain > 0:
        game.cleared += removed
        game.score += gained
        game.combo = chain
        if chain > game.max_combo:
            game.max_combo = chain
    return removed, gained, chain


def attempt_swap(game, r1, c1, r2, c2):
    if not game.active:
        return "NOT_INITIALIZED", None
    if game.status == store.STATUS_WON:
        return "WON", None
    if game.status == store.STATUS_OVER:
        return "GAME_OVER", None
    if not game.in_bounds(r1, c1) or not game.in_bounds(r2, c2):
        return "OUT_OF_BOUNDS", None
    if game.get(r1, c1) == game.get(r2, c2):
        return "SAME_COLOR", None
    if abs(r1 - r2) + abs(c1 - c2) != 1:
        return "NOT_ADJACENT", None
    before = game.snapshot()
    i1 = game.index(r1, c1)
    i2 = game.index(r2, c2)
    game.board[i1], game.board[i2] = game.board[i2], game.board[i1]
    if not query.mark_matches(game.board, game.w, game.h):
        game.board[i1], game.board[i2] = game.board[i2], game.board[i1]
        return "NO_MATCH", None
    history.push_snapshot(game, before)
    game.moves_left -= 1
    removed, gained, chain = resolve_cascades(game)
    update_status(game)
    info = (removed, gained, chain, game.score, game.moves_left, game.status)
    return None, info


def paint_cell(game, r, c, color):
    if not game.active:
        return "NOT_INITIALIZED"
    if game.status == store.STATUS_WON:
        return "WON"
    if game.status == store.STATUS_OVER:
        return "GAME_OVER"
    if not game.in_bounds(r, c):
        return "OUT_OF_BOUNDS"
    if color < 0 or color >= game.colors:
        return "BAD_COLOR"
    history.record(game)
    game.put(r, c, color)
    return None
