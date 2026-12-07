"""Create, update and delete transitions with invariant checks."""

import parser

STAT_MAX = 10000
POSS_MAX = 10000


def check_stats(args, start):
    """Validate four trailing integers in place; return (code, values)."""
    values = []
    for index in range(start, len(args)):
        ok, value = parser.parse_int(args[index])
        if not ok:
            return "ERR BAD_ARG", []
        values.append(value)
    if len(values) != 4:
        return "ERR USAGE", []
    goals, assists, shots, poss = values
    if goals < 0 or goals > STAT_MAX:
        return "ERR BAD_STAT", []
    if assists < 0 or assists > STAT_MAX:
        return "ERR BAD_STAT", []
    if shots < 0 or shots > STAT_MAX:
        return "ERR BAD_STAT", []
    if poss < 0 or poss > POSS_MAX:
        return "ERR BAD_POSS", []
    return None, values


def apply_team(st, hist, args):
    if len(args) != 2:
        return "ERR USAGE"
    tid = args[0]
    name = args[1]
    if not parser.valid_id(tid):
        return "ERR BAD_ID"
    if not parser.valid_name(name):
        return "ERR BAD_NAME"
    if st.find_team(tid) is not None:
        return "ERR DUP_TEAM"
    if not st.add_team(tid, name):
        return "ERR CAPACITY"
    hist.record({"kind": "team", "tid": tid})
    return "OK TEAM " + tid


def apply_game(st, hist, args):
    if len(args) != 6:
        return "ERR USAGE"
    gid = args[0]
    tid = args[1]
    if not parser.valid_id(gid):
        return "ERR BAD_ID"
    if not parser.valid_id(tid):
        return "ERR BAD_ID"
    code, values = check_stats(args, 2)
    if code is not None:
        return code
    goals, assists, shots, poss = values
    if st.find_team(tid) is None:
        return "ERR NO_TEAM"
    if st.find_game(gid) is not None:
        return "ERR DUP_GAME"
    if not st.add_game(gid, tid, goals, assists, shots, poss):
        return "ERR CAPACITY"
    hist.record({"kind": "game", "gid": gid})
    return "OK GAME " + gid


def apply_update(st, hist, args):
    if len(args) != 5:
        return "ERR USAGE"
    gid = args[0]
    if not parser.valid_id(gid):
        return "ERR BAD_ID"
    code, values = check_stats(args, 1)
    if code is not None:
        return code
    game = st.find_game(gid)
    if game is None:
        return "ERR NO_GAME"
    hist.record({
        "kind": "update",
        "gid": gid,
        "goals": game.goals,
        "assists": game.assists,
        "shots": game.shots,
        "poss": game.poss,
    })
    game.goals = values[0]
    game.assists = values[1]
    game.shots = values[2]
    game.poss = values[3]
    return "OK UPDATE " + gid


def apply_del(st, hist, args):
    if len(args) != 1:
        return "ERR USAGE"
    gid = args[0]
    if not parser.valid_id(gid):
        return "ERR BAD_ID"
    game = st.find_game(gid)
    if game is None:
        return "ERR NO_GAME"
    hist.record({
        "kind": "del",
        "gid": gid,
        "tid": game.tid,
        "goals": game.goals,
        "assists": game.assists,
        "shots": game.shots,
        "poss": game.poss,
    })
    if not st.remove_game(gid):
        return "ERR NO_GAME"
    return "OK DEL " + gid
