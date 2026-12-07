"""Board matching and legal-move discovery."""


def mark_matches(board, w, h):
    marks = [False] * (w * h)
    for r in range(h):
        c = 0
        while c < w:
            value = board[r * w + c]
            end = c + 1
            while end < w and board[r * w + end] == value:
                end += 1
            if value >= 0 and end - c >= 3:
                for k in range(c, end):
                    marks[r * w + k] = True
            c = end
    for c in range(w):
        r = 0
        while r < h:
            value = board[r * w + c]
            end = r + 1
            while end < h and board[end * w + c] == value:
                end += 1
            if value >= 0 and end - r >= 3:
                for k in range(r, end):
                    marks[k * w + c] = True
            r = end
    return [i for i in range(w * h) if marks[i]]


def count_matches(board, w, h):
    return len(mark_matches(board, w, h))


def available_swaps(game):
    candidates = []
    directions = ((0, 1), (1, 0))
    for r in range(game.h):
        for c in range(game.w):
            for dr, dc in directions:
                nr = r + dr
                nc = c + dc
                if nr >= game.h or nc >= game.w:
                    continue
                if game.get(r, c) == game.get(nr, nc):
                    continue
                trial = list(game.board)
                a = r * game.w + c
                b = nr * game.w + nc
                trial[a], trial[b] = trial[b], trial[a]
                matched = count_matches(trial, game.w, game.h)
                if matched > 0:
                    candidates.append({
                        "r1": r, "c1": c, "r2": nr, "c2": nc, "matches": matched
                    })
    return candidates
