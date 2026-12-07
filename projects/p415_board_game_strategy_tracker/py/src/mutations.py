from parser import err, in_range, to_int, valid_token
from store import (MAX_POINTS, MAX_RISK, MAX_TARGET, MAX_TURNS,
                   copy_play, make_play)


def do_init(st, fields):
    """Create the session profile exactly once."""
    if len(fields) != 4:
        return err("SYNTAX")
    name = fields[1]
    if not valid_token(name):
        return err("TOKEN")
    target, bad = to_int(fields[2])
    if bad is not None:
        return bad
    if not in_range(target, 0, MAX_TARGET):
        return err("RANGE")
    max_turns, bad = to_int(fields[3])
    if bad is not None:
        return bad
    if not in_range(max_turns, 1, MAX_TURNS):
        return err("RANGE")
    if st.active:
        return err("INIT")
    st.init(name, target, max_turns)
    return "OK INIT " + name + " " + str(target) + " " + str(max_turns)


def do_add(st, hist, fields):
    if len(fields) != 5:
        return err("SYNTAX")
    pid = fields[1]
    name = fields[2]
    if not valid_token(pid) or not valid_token(name):
        return err("TOKEN")
    points, bad = to_int(fields[3])
    if bad is not None:
        return bad
    if not in_range(points, -MAX_POINTS, MAX_POINTS):
        return err("RANGE")
    risk, bad = to_int(fields[4])
    if bad is not None:
        return bad
    if not in_range(risk, 0, MAX_RISK):
        return err("RANGE")
    if st.has(pid):
        return err("DUP")
    if st.at_capacity():
        return err("CAP")
    turn = st.next_turn()
    play = make_play(pid, name, points, risk, turn)
    st.insert(play)
    hist.record("ADD", play)
    return "OK ADD " + pid + " " + str(turn)


def do_upd(st, hist, fields):
    if len(fields) != 4:
        return err("SYNTAX")
    pid = fields[1]
    if not valid_token(pid):
        return err("TOKEN")
    points, bad = to_int(fields[2])
    if bad is not None:
        return bad
    if not in_range(points, -MAX_POINTS, MAX_POINTS):
        return err("RANGE")
    risk, bad = to_int(fields[3])
    if bad is not None:
        return bad
    if not in_range(risk, 0, MAX_RISK):
        return err("RANGE")
    idx = st.index_of(pid)
    if idx < 0:
        return err("NOT_FOUND")
    snapshot = copy_play(st.plays[idx])
    hist.record("UPD", snapshot)
    st.plays[idx]["points"] = points
    st.plays[idx]["risk"] = risk
    return "OK UPD " + pid


def do_del(st, hist, fields):
    if len(fields) != 2:
        return err("SYNTAX")
    pid = fields[1]
    if not valid_token(pid):
        return err("TOKEN")
    idx = st.index_of(pid)
    if idx < 0:
        return err("NOT_FOUND")
    snapshot = copy_play(st.plays[idx])
    hist.record("DEL", snapshot)
    st.remove_at(idx)
    return "OK DEL " + pid
