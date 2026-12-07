from store import occupied_map, piece_cells, in_board


def sorted_pieces(game, kind=None, placed=None):
    result = []
    for pid in sorted(game.pieces):
        piece = game.pieces[pid]
        if kind is not None and piece.kind != kind:
            continue
        if placed is not None and piece.placed != placed:
            continue
        result.append(piece)
    return result


def piece_hits(game, piece):
    if not piece.placed:
        return 0
    return sum(1 for x, y in piece_cells(piece)
               if in_board(game, x, y) and game.target[y][x])


def target_total(game):
    total = 0
    for y in range(game.height):
        for x in range(game.width):
            if game.target[y][x]:
                total += 1
    return total


def coverage_counts(game):
    marks = occupied_map(game)
    covered = 0
    off_target = 0
    for x, y in marks:
        if game.target[y][x]:
            covered += 1
        else:
            off_target += 1
    return {
        "target": target_total(game),
        "covered": covered,
        "off": off_target,
        "placed": sum(1 for p in game.pieces.values() if p.placed),
        "area": len(marks),
    }


def board_rows(game):
    marks = occupied_map(game)
    rows = []
    for y in range(game.height):
        chunks = []
        for x in range(game.width):
            marked = (x, y) in marks
            target = game.target[y][x]
            if marked and target:
                chunks.append("X")
            elif marked:
                chunks.append("o")
            elif target:
                chunks.append(".")
            else:
                chunks.append("-")
        rows.append("".join(chunks))
    return rows


def format_piece(game, piece):
    if piece.placed:
        hit = piece_hits(game, piece)
        state = "p=1"
    else:
        hit = 0
        state = "p=0"
    return "P %d %s %d rot=%d x=%d y=%d %s hit=%d" % (
        piece.pid, piece.kind, piece.size, piece.rot,
        piece.x, piece.y, state, hit)


def state_lines(game):
    counts = coverage_counts(game)
    lines = ["STATE w=%d h=%d placed=%d target=%d covered=%d off=%d area=%d" % (
        game.width, game.height, counts["placed"], counts["target"],
        counts["covered"], counts["off"], counts["area"])]
    for row in board_rows(game):
        lines.append("ROW " + row)
    lines.append("PIECES")
    for piece in sorted_pieces(game):
        lines.append(format_piece(game, piece))
    lines.append("END")
    return lines
