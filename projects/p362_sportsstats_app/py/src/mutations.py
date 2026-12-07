"""Create, update and delete state transitions with pre-flight guards."""

import parser
import store as st


def do_add(store, hist, fields):
    """ADD pid name team role — snapshot then insert a new player."""
    if len(fields) != 5:
        return ["ERR ARG"]
    pid = parser.parse_int(fields[1], 1, 999999)
    if pid is None:
        return ["ERR ARG"]
    if not parser.valid_ident(fields[2]):
        return ["ERR ARG"]
    if not parser.valid_ident(fields[3]):
        return ["ERR ARG"]
    if not parser.valid_ident(fields[4]):
        return ["ERR ARG"]
    err = st.add_error(store, pid)
    if err is not None:
        return [err]
    hist.snapshot(store, "ADD")
    st.add_player(store, pid, fields[2], fields[3], fields[4])
    return ["OK ADD %d" % pid]


def do_record(store, hist, fields):
    """RECORD pid match points minutes assists — replace or append one line."""
    if len(fields) != 6:
        return ["ERR ARG"]
    pid = parser.parse_int(fields[1], 1, 999999)
    mid = parser.parse_int(fields[2], 1, 999999)
    points = parser.parse_int(fields[3], 0, 100000)
    minutes = parser.parse_int(fields[4], 0, 100000)
    assists = parser.parse_int(fields[5], 0, 100000)
    if pid is None or mid is None:
        return ["ERR ARG"]
    if points is None or minutes is None or assists is None:
        return ["ERR ARG"]
    err = st.record_error(store, pid, mid)
    if err is not None:
        return [err]
    hist.snapshot(store, "RECORD")
    st.put_record(store, pid, mid, points, minutes, assists)
    return ["OK RECORD %d %d %d" % (pid, mid, points)]


def do_del(store, hist, fields):
    """DEL pid — remove a player together with every match record."""
    if len(fields) != 2:
        return ["ERR ARG"]
    pid = parser.parse_int(fields[1], 1, 999999)
    if pid is None:
        return ["ERR ARG"]
    if st.find_player(store, pid) is None:
        return ["ERR NO_ID"]
    hist.snapshot(store, "DEL")
    st.remove_player(store, pid)
    return ["OK DEL %d" % pid]
