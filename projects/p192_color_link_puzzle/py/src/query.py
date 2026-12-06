import parser


def query_cell(game, tokens):
    if len(tokens) != 4:
        return parser.fail("ARGS")
    row = parser.parse_int(tokens[2])
    col = parser.parse_int(tokens[3])
    if row is None or col is None:
        return parser.fail("ARG")
    if not (1 <= row <= game.rows and 1 <= col <= game.cols):
        return parser.fail("RANGE")
    value = game.get(row - 1, col - 1)
    shown = "." if value == 0 else str(value)
    return "CELL %d %d %s" % (row, col, shown)


def query_color(game, tokens):
    if len(tokens) != 3:
        return parser.fail("ARGS")
    value = parser.parse_int(tokens[2])
    if value is None:
        return parser.fail("ARG")
    if not parser.is_color(value):
        return parser.fail("COLOR")
    counts = game.color_counts()
    return "COLOR %d %d" % (value, counts.get(value, 0))


def handle_query(game, tokens):
    if not game.initialized:
        return parser.fail("NOSTATE")
    if len(tokens) < 2:
        return parser.fail("ARGS")
    sub = tokens[1].upper()
    if sub == "CELL":
        return query_cell(game, tokens)
    if sub == "COLOR":
        return query_color(game, tokens)
    if sub == "FREE":
        if len(tokens) != 2:
            return parser.fail("ARGS")
        return "FREE %d" % game.empty()
    return parser.fail("ARGS")
