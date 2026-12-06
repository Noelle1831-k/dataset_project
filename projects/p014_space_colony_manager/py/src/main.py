import sys
from parser import parse_line, parse_int, valid_planet, valid_type, require_args
from store import Colony
import mutations
import history
import analytics


def run():
    colony = None
    undo_stack = []
    for raw in sys.stdin:
        command, args = parse_line(raw)
        if command is None:
            continue
        if command == "QUIT":
            if require_args(args, 0):
                break
            print("ERR ARG")
        elif command == "INIT":
            if not require_args(args, 3):
                print("ERR ARG")
                continue
            planet = valid_planet(args[0])
            if planet is None:
                print("ERR PLANET")
                continue
            credits = parse_int(args[1], 0, 100000000)
            alloys = parse_int(args[2], 0, 100000000)
            if credits is None or alloys is None:
                print("ERR ARG")
                continue
            colony = Colony(planet, credits, alloys)
            history.clear_history(undo_stack)
            print("INIT {} turn=0 credits={} alloys={} energy=30 food=20 pop=4 cap=4".format(
                planet, credits, alloys
            ))
        elif command == "BUILD":
            if not require_args(args, 1):
                print("ERR ARG")
                continue
            if colony is None:
                print("ERR NO_INIT")
                continue
            kind = valid_type(args[0])
            if kind is None:
                print("ERR TYPE")
                continue
            print(mutations.build(colony, kind, undo_stack))
        elif command == "UPGRADE":
            if not require_args(args, 1):
                print("ERR ARG")
                continue
            if colony is None:
                print("ERR NO_INIT")
                continue
            ident = parse_int(args[0], 1, 100000000)
            print("ERR ARG" if ident is None else mutations.upgrade(colony, ident, undo_stack))
        elif command == "DEMOLISH":
            if not require_args(args, 1):
                print("ERR ARG")
                continue
            if colony is None:
                print("ERR NO_INIT")
                continue
            ident = parse_int(args[0], 1, 100000000)
            print("ERR ARG" if ident is None else mutations.demolish(colony, ident, undo_stack))
        elif command == "STEP":
            if not require_args(args, 1):
                print("ERR ARG")
                continue
            ticks = parse_int(args[0], 1, 50)
            if ticks is None:
                print("ERR TICKS")
                continue
            if colony is None:
                print("ERR NO_INIT")
                continue
            print(mutations.advance(colony, ticks, undo_stack))
        elif command == "UNDO":
            if not require_args(args, 0):
                print("ERR ARG")
                continue
            if colony is None:
                print("ERR NO_INIT")
                continue
            previous = history.restore_snapshot(undo_stack)
            if previous is None:
                print("ERR NO_UNDO")
                continue
            colony = previous
            print(history.undo_result(colony, undo_stack))
        elif command == "REPORT":
            if len(args) > 1:
                print("ERR ARG")
                continue
            if colony is None:
                print("ERR NO_INIT")
                continue
            kind = None
            if args:
                kind = valid_type(args[0])
                if kind is None and args[0].upper() != "ALL":
                    print("ERR TYPE")
                    continue
            print(analytics.render_report(colony, kind))
        else:
            print("ERR CMD")
    return 0


if __name__ == "__main__":
    sys.exit(run())
