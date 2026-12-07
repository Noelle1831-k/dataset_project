import sys

from parser import tokenize
from store import World
from history import History
from mutations import do_init, do_recruit, do_move, do_attack
from query import do_query, do_state
from analytics import do_stats


def run_command(world, hist, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "INIT":
        return [do_init(world, hist, args)]
    if cmd == "RECRUIT":
        return [do_recruit(world, hist, args)]
    if cmd == "MOVE":
        return [do_move(world, hist, args)]
    if cmd == "ATTACK":
        return [do_attack(world, hist, args)]
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR ARGS"]
        if hist.is_empty():
            return ["ERR EMPTY"]
        name = hist.undo(world)
        if name is None:
            return ["ERR EMPTY"]
        return ["OK UNDO " + name]
    if cmd == "STATE":
        return [do_state(world, args)]
    if cmd == "QUERY":
        return [do_query(world, args)]
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR ARGS"]
        return do_stats(world)
    return ["ERR CMD"]


def process_line(world, hist, line):
    tokens = tokenize(line)
    if len(tokens) == 0:
        return True
    if tokens[0].upper() == "QUIT":
        return False
    for out in run_command(world, hist, tokens):
        print(out)
    return True


def main():
    world = World()
    hist = History()
    data = sys.stdin.read()
    lines = data.splitlines()
    i = 0
    while i < len(lines):
        line = lines[i]
        i += 1
        if not process_line(world, hist, line):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
