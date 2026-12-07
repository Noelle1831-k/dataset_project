from store import in_board, piece_cells


def contribution(game, piece):
    if not piece.placed:
        return (0, 0, 0)
    hit = 0
    off = 0
    for x, y in piece_cells(piece):
        if not in_board(game, x, y):
            continue
        if game.target[y][x]:
            hit += 1
        else:
            off += 1
    return (hit * 10 - off * 3, hit, off)


def rank_pieces(game, limit=5):
    entries = []
    for pid in sorted(game.pieces):
        piece = game.pieces[pid]
        if not piece.placed:
            continue
        score, hit, off = contribution(game, piece)
        entries.append({
            "id": pid,
            "score": score,
            "hit": hit,
            "off": off,
        })
    entries.sort(key=lambda item: (-item["score"], item["id"]))
    result = []
    for index in range(len(entries)):
        if index >= limit:
            break
        result.append(entries[index])
    return result


def winner(game):
    ranked = rank_pieces(game, 1)
    if not ranked:
        return None
    return ranked[0]
