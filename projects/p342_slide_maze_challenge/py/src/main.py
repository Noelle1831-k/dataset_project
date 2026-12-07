"""Command router and stdin execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def fail(code):
    print("ERR " + code)


def run_command(maze, text):
    tokens = parser.split_line(text)
    if not tokens:
        return True
    command = tokens[0]
    if command == "QUIT":
        if len(tokens) == 1:
            return False
        fail("ARGS")
        return True
    if command == "INIT":
        if len(tokens) < 2 or not parser.valid_id(tokens[1]):
            fail("BAD_ID" if len(tokens) >= 2 else "ARGS")
            return True
        parsed = parser.parse_init(tokens)
        if parsed is None:
            fail("ARGS")
            return True
        ident, rows, cols, cells = parsed
        if maze.find(ident) is not None:
            fail("EXISTS")
            return True
        problem = maze.add(ident, rows, cols, cells)
        if problem is not None:
            fail(problem)
            return True
        print("OK INIT " + ident)
        return True
    if command == "MOVE":
        if len(tokens) != 4:
            fail("ARGS")
            return True
        level = maze.find(tokens[1])
        direction = parser.parse_dir(tokens[2])
        steps = parser.parse_int(tokens[3], 1, 99)
        if level is None:
            fail("NO_LEVEL")
        elif direction is None:
            fail("BAD_DIR")
        elif steps is None:
            fail("RANGE")
        elif level.status == "SOLVED":
            fail("SOLVED")
        else:
            mutations.apply_move(level, direction, steps)
            print("OK MOVE %s %d %d %d %d %s" % (
                level.id, level.px, level.py, level.moves,
                level.score, level.status))
        return True
    if command == "UNDO":
        if len(tokens) != 2:
            fail("ARGS")
            return True
        level = maze.find(tokens[1])
        if level is None:
            fail("NO_LEVEL")
        elif not history.undo(level):
            fail("NO_HISTORY")
        else:
            print("OK UNDO " + level.id)
        return True
    if command == "STATE":
        if len(tokens) != 2:
            fail("ARGS")
            return True
        level = maze.find(tokens[1])
        if level is None:
            fail("NO_LEVEL")
        else:
            print(query.state_line(level))
        return True
    if command == "RANK":
        if len(tokens) != 2:
            fail("ARGS")
            return True
        top_k = parser.parse_int(tokens[1], 1, 100)
        if top_k is None:
            fail("RANGE")
            return True
        for row in ranking.rank_lines(maze, top_k):
            print(row)
        return True
    if command == "STATS":
        if len(tokens) != 1:
            fail("ARGS")
        else:
            print(analytics.stats_line(maze))
        return True
    if command == "DELETE":
        if len(tokens) != 2:
            fail("ARGS")
            return True
        if not maze.delete(tokens[1]):
            fail("NO_LEVEL")
        else:
            print("OK DELETE " + tokens[1])
        return True
    fail("UNKNOWN")
    return True


def main():
    maze = store.Store()
    for line in sys.stdin:
        if not run_command(maze, line):
            break


if __name__ == "__main__":
    main()
