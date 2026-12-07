import sys

from parser import split_line, parse_int, parse_role, parse_command, is_all
from store import create_state
from mutations import initialize, recruit, dismiss, deploy
from history import History
from ranking import rank_rows, unit_score
from analytics import stats_line, battle


def emit(text):
    print(text)


def handle_rank(tokens, state):
    if len(tokens) < 2 or len(tokens) > 4:
        emit("ERR ARGS")
        return
    limit = parse_int(tokens[1], 0, 32)
    if limit is None:
        emit("ERR ARGS")
        return
    role = None
    min_power = 0
    if len(tokens) >= 3:
        if not is_all(tokens[2]):
            role = parse_role(tokens[2])
            if role is None:
                emit("ERR ROLE")
                return
    if len(tokens) == 4:
        min_power = parse_int(tokens[3], 0, 500)
        if min_power is None:
            emit("ERR ARGS")
            return
    rows = rank_rows(state, limit, role, min_power)
    emit(f"RANK {len(rows)}")
    for position, uid, role_name, score in rows:
        emit(f"{position} {uid} {role_name} {score}")


def handle(tokens, state, history):
    command = parse_command(tokens[0])
    if command == "QUIT":
        return False
    if command == "INIT":
        if len(tokens) != 1:
            emit("ERR ARGS")
        else:
            initialize(state)
            history.clear()
            emit("OK INIT")
        return True
    if command == "RECRUIT":
        if len(tokens) != 6:
            emit("ERR ARGS")
        else:
            uid = parse_int(tokens[1], 1, 9999)
            role = parse_role(tokens[2])
            power = parse_int(tokens[3], 1, 500)
            armor = parse_int(tokens[4], 0, 300)
            hp = parse_int(tokens[5], 20, 2000)
            if uid is None or power is None or armor is None or hp is None:
                emit("ERR ARGS")
            elif role is None:
                emit("ERR ROLE")
            else:
                status, code, unit = recruit(state, uid, role, power, armor, hp)
                if status == "OK":
                    history.record("RECRUIT", uid)
                    emit(f"OK RECRUIT {uid} {unit_score(unit)}")
                else:
                    emit(f"ERR {code}")
        return True
    if command == "DISMISS":
        if len(tokens) != 2:
            emit("ERR ARGS")
        else:
            uid = parse_int(tokens[1], 1, 9999)
            if uid is None:
                emit("ERR ARGS")
            else:
                status, code, snap = dismiss(state, uid)
                if status == "OK":
                    history.record("DISMISS", snap)
                    emit(f"OK DISMISS {uid}")
                else:
                    emit(f"ERR {code}")
        return True
    if command == "DEPLOY":
        if len(tokens) != 2:
            emit("ERR ARGS")
        else:
            uid = parse_int(tokens[1], 1, 9999)
            if uid is None:
                emit("ERR ARGS")
            else:
                status, code, unit = deploy(state, uid)
                if status == "OK":
                    history.record("DEPLOY", uid)
                    count = 0
                    for member in state.units:
                        if member.deployed:
                            count += 1
                    emit(f"OK DEPLOY {uid} {count}")
                else:
                    emit(f"ERR {code}")
        return True
    if command == "UNDO":
        if len(tokens) != 1:
            emit("ERR ARGS")
        else:
            result = history.undo(state)
            if result is None:
                emit("ERR NO_HISTORY")
            else:
                kind, uid = result
                emit(f"OK UNDO {kind} {uid}")
        return True
    if command == "BATTLE":
        if len(tokens) != 4:
            emit("ERR ARGS")
            return True
        power = parse_int(tokens[1], -1000000, 1000000)
        armor = parse_int(tokens[2], -1000000, 1000000)
        hp = parse_int(tokens[3], -1000000, 1000000)
        if power is None or armor is None or hp is None:
            emit("ERR ARGS")
        elif power < 1 or power > 9999 or armor < 0 or armor > 9999 or hp < 1 or hp > 99999:
            emit("ERR BATTLE_RANGE")
        else:
            result = battle(state, power, armor, hp)
            if result is None:
                emit("ERR NO_SQUAD")
            else:
                won, rounds, remaining = result
                if won:
                    emit(f"BATTLE WIN {rounds} {remaining}")
                else:
                    emit(f"BATTLE LOSE {rounds} {remaining}")
        return True
    if command == "RANK":
        handle_rank(tokens, state)
        return True
    if command == "STATS":
        if len(tokens) != 1:
            emit("ERR ARGS")
        else:
            emit(stats_line(state))
        return True
    emit("ERR UNKNOWN")
    return True


def main():
    state = create_state()
    history = History()
    for line in sys.stdin:
        tokens = split_line(line)
        if tokens is None:
            continue
        if not handle(tokens, state, history):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
