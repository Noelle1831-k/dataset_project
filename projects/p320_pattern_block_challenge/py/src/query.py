"""Read-only board, inventory, free-region, ranking and hint queries."""

from store import board_get, find_piece, piece_cell_count
import ranking


def query_board(state):
    lines = ["BOARD %d %d" % (state.width, state.height)]
    for y in range(state.height):
        row = []
        for x in range(state.width):
            row.append("#" if board_get(state, x, y) else ".")
        lines.append("".join(row))
    return lines


def query_piece(state, block_id):
    piece = find_piece(state, block_id)
    if piece is None:
        return ["ERR NOT_FOUND"]
    head = "PIECE %s %s %d" % (piece.id, piece.shape, piece.size)
    if not piece.placed:
        return [head + " UNPLACED"]
    return ["%s %d %d %d %d" % (head, piece.x, piece.y, piece.rot,
                                 piece_cell_count(piece))]


def query_free(state):
    width = state.width
    height = state.height
    seen = [False] * (width * height)
    free = 0
    components = 0
    largest = 0
    for sy in range(height):
        for sx in range(width):
            if board_get(state, sx, sy):
                continue
            free += 1
            index = sy * width + sx
            if seen[index]:
                continue
            components += 1
            size = 0
            queue = [(sx, sy)]
            seen[index] = True
            while queue:
                x, y = queue.pop()
                size += 1
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if nx < 0 or ny < 0 or nx >= width or ny >= height:
                        continue
                    nindex = ny * width + nx
                    if seen[nindex] or board_get(state, nx, ny):
                        continue
                    seen[nindex] = True
                    queue.append((nx, ny))
            if size > largest:
                largest = size
    return ["FREE %d %d %d" % (free, components, largest)]


def query_top(state, limit):
    placed = ranking.top_placed(state)
    shown = placed[:limit]
    lines = ["TOP %d" % len(shown)]
    for piece in shown:
        lines.append("%s %d" % (piece.id, piece_cell_count(piece)))
    return lines


def query_hint(state):
    candidate = ranking.find_hint(state)
    if candidate is None:
        return ["HINT NONE"]
    piece, x, y, rot, count = candidate
    return ["HINT %s %d %d %d %d" % (piece.id, x, y, rot, count)]
