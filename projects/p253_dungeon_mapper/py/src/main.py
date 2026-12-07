"""Command router and stdin-to-stdout execution loop."""
import sys
import analytics
import history
import mutations
import parser
import ranking
import store


def require_length(tokens, expected):
    if len(tokens) != expected:
        raise parser.CliError("SYNTAX")


def dispatch(state, tokens):
    command = tokens[0]
    if command == "INIT":
        require_length(tokens, 3)
        width = parser.parse_int(tokens[1])
        height = parser.parse_int(tokens[2])
        if width < 1 or width > store.MAX_DIM:
            raise parser.CliError("RANGE")
        if height < 1 or height > store.MAX_DIM:
            raise parser.CliError("RANGE")
        store.init_state(state, width, height)
        return "OK INIT " + str(width) + " " + str(height)
    if command == "TILE":
        require_length(tokens, len(tokens))
        if len(tokens) < 2:
            raise parser.CliError("SYNTAX")
        action = tokens[1]
        if action == "ADD":
            require_length(tokens, 7)
            tile_id = tokens[2]
            if not parser.valid_id(tile_id):
                raise parser.CliError("ID")
            kind = parser.parse_kind(tokens[3])
            x = parser.parse_int(tokens[4])
            y = parser.parse_int(tokens[5])
            value = parser.parse_int(tokens[6])
            mutations.add_tile(state, tile_id, kind, x, y, value)
            return "OK ADD " + tile_id
        if action == "EDIT":
            require_length(tokens, 6)
            tile_id = tokens[2]
            if not parser.valid_id(tile_id):
                raise parser.CliError("ID")
            x = parser.parse_int(tokens[3])
            y = parser.parse_int(tokens[4])
            value = parser.parse_int(tokens[5])
            mutations.edit_tile(state, tile_id, x, y, value)
            return "OK EDIT " + tile_id
        if action == "DEL":
            require_length(tokens, 3)
            tile_id = tokens[2]
            if not parser.valid_id(tile_id):
                raise parser.CliError("ID")
            mutations.delete_tile(state, tile_id)
            return "OK DEL " + tile_id
        raise parser.CliError("SYNTAX")
    if command == "LINK":
        require_length(tokens, 3)
        first = tokens[1]
        second = tokens[2]
        if not parser.valid_id(first) or not parser.valid_id(second):
            raise parser.CliError("ID")
        mutations.link_tiles(state, first, second)
        return "OK LINK " + first + " " + second
    if command == "UNDO":
        require_length(tokens, 1)
        history.undo(state)
        return "OK UNDO"
    if command == "SCORE":
        require_length(tokens, 1)
        return analytics.score_report(state)
    if command == "TOP":
        if len(tokens) != 3 and len(tokens) != 4:
            raise parser.CliError("SYNTAX")
        k = parser.parse_int(tokens[1])
        kind = 0
        if len(tokens) == 4:
            kind = parser.parse_kind(tokens[3])
        return ranking.format_top(state, k, kind)
    if command == "STATS":
        require_length(tokens, 1)
        return analytics.stats_report(state)
    if command == "QUIT":
        require_length(tokens, 1)
        return "__QUIT__"
    raise parser.CliError("UNKNOWN")


def run(instream):
    state = store.new_state()
    for raw_line in instream:
        tokens = parser.split_line(raw_line)
        if len(tokens) == 0:
            continue
        try:
            output = dispatch(state, tokens)
        except parser.CliError as error:
            print("ERR " + error.code)
            continue
        if output == "__QUIT__":
            break
        if output is not None:
            print(output)
    return 0


if __name__ == "__main__":
    run(sys.stdin)
