"""Deterministic multi-key colour ranking used by the STATS report."""

from parser import MAX_COLOR


def rank_colors(store, top_k):
    """Rank colours by covered cells descending, then colour id ascending."""
    board = []
    for color in range(1, MAX_COLOR + 1):
        count = len(store.color_cells(color))
        if count > 0:
            board.append([count, color])
    for i in range(1, len(board)):
        key = board[i]
        j = i - 1
        while j >= 0:
            other = board[j]
            better = other[0] < key[0]
            tie = other[0] == key[0] and other[1] > key[1]
            if better or tie:
                board[j + 1] = other
                j -= 1
            else:
                break
        board[j + 1] = key
    out = []
    limit = top_k
    if limit > len(board):
        limit = len(board)
    for i in range(limit):
        out.append(board[i][1])
    return out


def format_top(store, top_k):
    picked = rank_colors(store, top_k)
    if not picked:
        return "-"
    text = ""
    for i in range(len(picked)):
        if i > 0:
            text += ","
        text += str(picked[i])
    return text
