import sys
from analytics import progress_bps
from history import undo
from mutations import create_session, put_word, remove_goal, remove_session, remove_word, set_goal
from parser import in_range, parse_int, require_argc, split_args, valid_term
from query import query_goal
from ranking import rank_goals
from store import find_goal, new_state

def read_number(token, low, high):
    value = parse_int(token)
    if value is None:
        return None, "BAD_INT"
    if not in_range(value, low, high):
        return None, "RANGE"
    return value, None

def run(lines):
    state = new_state()
    history = []
    for raw in lines:
        args = split_args(raw)
        if not args:
            continue
        command = args[0]
        if command == "QUIT":
            break
        if command == "GOAL":
            if not require_argc(args, 3):
                print("ERR BAD_ARGS")
                continue
            gid, error = read_number(args[1], 1, 1000000)
            target, error2 = read_number(args[2], 1, 100000)
            if error or error2:
                print(f"ERR {error or error2}")
                continue
            failure = set_goal(state, history, gid, target)
            print(f"ERR {failure}" if failure else f"OK GOAL {gid} {target}")
        elif command == "SESSION":
            if not require_argc(args, 5):
                print("ERR BAD_ARGS")
                continue
            nums = [read_number(args[i], low, high) for i, low, high in ((1, 1, 1000000), (2, 1, 1000000), (3, 1, 1440), (4, 0, 10000))]
            bad = next((err for value, err in nums if err), None)
            if bad:
                print(f"ERR {bad}")
                continue
            sid, gid, minutes, day = (value for value, _ in nums)
            if find_goal(state, gid) is None:
                print("ERR NO_GOAL")
                continue
            failure = create_session(state, history, sid, gid, minutes, day)
            print(f"ERR {failure}" if failure else f"OK SESSION {sid} {gid} {minutes} {day}")
        elif command == "WORD":
            if not require_argc(args, 5) or not valid_term(args[3]):
                print("ERR BAD_ARGS")
                continue
            wid, error = read_number(args[1], 1, 1000000)
            mastery, error2 = read_number(args[4], 0, 100)
            if error or error2:
                print(f"ERR {error or error2}")
                continue
            gid, error3 = read_number(args[2], 1, 1000000)
            if error3:
                print(f"ERR {error3}")
                continue
            if find_goal(state, gid) is None:
                print("ERR NO_GOAL")
                continue
            failure = put_word(state, history, wid, gid, args[3], mastery)
            print(f"ERR {failure}" if failure else f"OK WORD {wid} {gid} {args[3]} {mastery}")
        elif command == "DROP":
            if not require_argc(args, 3) or args[1] not in ("G", "S", "W"):
                print("ERR BAD_ARGS")
                continue
            ident, error = read_number(args[2], 1, 1000000)
            if error:
                print(f"ERR {error}")
                continue
            handlers = {"G": remove_goal, "S": remove_session, "W": remove_word}
            failure = handlers[args[1]](state, history, ident)
            print(f"ERR {failure}" if failure else f"OK DROP {args[1]} {ident}")
        elif command == "UNDO":
            if not require_argc(args, 1):
                print("ERR BAD_ARGS")
                continue
            action = undo(history, state)
            print("ERR EMPTY_HISTORY" if action is None else f"OK UNDO {action}")
        elif command == "QUERY":
            if not require_argc(args, 4):
                print("ERR BAD_ARGS")
                continue
            gid, error = read_number(args[1], 1, 1000000)
            low, error2 = read_number(args[2], 0, 10000)
            high, error3 = read_number(args[3], 0, 10000)
            if error or error2 or error3:
                print(f"ERR {error or error2 or error3}")
                continue
            if low > high:
                print("ERR RANGE")
                continue
            if find_goal(state, gid) is None:
                print("ERR NO_GOAL")
                continue
            for line in query_goal(state, gid, low, high):
                print(line)
        elif command == "RANK":
            if not require_argc(args, 2):
                print("ERR BAD_ARGS")
                continue
            limit, error = read_number(args[1], 1, 1000)
            if error:
                print(f"ERR {error}")
                continue
            rows = rank_goals(state, limit)
            if not rows:
                print("RANK 0")
            for line in rows:
                print(line)
        else:
            print("ERR UNKNOWN")

def main():
    run(sys.stdin.read().splitlines())

if __name__ == "__main__":
    main()
