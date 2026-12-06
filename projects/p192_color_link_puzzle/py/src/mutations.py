from collections import deque

import history
import parser


def init_game(game, tokens):
    if not parser.has_args(tokens, 2):
        return parser.fail("ARGS")
    values = parser.parse_numbers(tokens, 2)
    if values is None:
        return parser.fail("ARG")
    rows, cols = values
    if rows < 1 or rows > 10 or cols < 1 or cols > 10:
        return parser.fail("RANGE")
    game.reset(rows, cols)
    return "OK INIT %d %d" % (rows, cols)


def add_block(game, tokens):
    if not parser.has_args(tokens, 3):
        return parser.fail("ARGS")
    values = parser.parse_numbers(tokens, 3)
    if values is None:
        return parser.fail("ARG")
    if not game.initialized:
        return parser.fail("NOSTATE")
    row, col, color = values
    if not (1 <= row <= game.rows and 1 <= col <= game.cols):
        return parser.fail("RANGE")
    if not parser.is_color(color):
        return parser.fail("COLOR")
    if game.get(row - 1, col - 1) != 0:
        return parser.fail("OCCUPIED")
    history.record(game)
    game.set(row - 1, col - 1, color)
    game.adds += 1
    return "OK ADD %d %d %d" % (row, col, color)


def shortest_path(game, r1, c1, r2, c2):
    queue = deque()
    distance = [[-1 for _ in range(game.cols)] for _ in range(game.rows)]
    queue.append((r1, c1))
    distance[r1][c1] = 0
    moves = [(-1, 0), (1, 0), (0, -1), (0, 1)]
    while queue:
        row, col = queue.popleft()
        if row == r2 and col == c2:
            return distance[row][col]
        for dr, dc in moves:
            nr, nc = row + dr, col + dc
            if not game.inside(nr, nc):
                continue
            if distance[nr][nc] != -1:
                continue
            if game.board[nr][nc] != 0 and not (nr == r2 and nc == c2):
                continue
            distance[nr][nc] = distance[row][col] + 1
            queue.append((nr, nc))
    return 0


def link_blocks(game, tokens):
    if not parser.has_args(tokens, 4):
        return parser.fail("ARGS")
    values = parser.parse_numbers(tokens, 4)
    if values is None:
        return parser.fail("ARG")
    if not game.initialized:
        return parser.fail("NOSTATE")
    r1, c1, r2, c2 = values
    if not (1 <= r1 <= game.rows and 1 <= c1 <= game.cols):
        return parser.fail("RANGE")
    if not (1 <= r2 <= game.rows and 1 <= c2 <= game.cols):
        return parser.fail("RANGE")
    if r1 == r2 and c1 == c2:
        return parser.fail("SAME")
    a = game.get(r1 - 1, c1 - 1)
    b = game.get(r2 - 1, c2 - 1)
    if a == 0 or b == 0:
        return parser.fail("EMPTY")
    if a != b:
        return parser.fail("COLOR")
    steps = shortest_path(game, r1 - 1, c1 - 1, r2 - 1, c2 - 1)
    if steps == 0:
        return parser.fail("NO_PATH")
    history.record(game)
    gain = 100 + 5 * a + 10 * (steps - 1)
    game.score += gain
    game.moves += 1
    game.links += 1
    game.set(r1 - 1, c1 - 1, 0)
    game.set(r2 - 1, c2 - 1, 0)
    return "OK LINK %d %d %d %d %d %d %d %d" % (r1, c1, r2, c2, a, steps, gain, game.score)
