"""Create / update / delete state transitions and their guards."""

import history
import parser
import store

FID_LO, FID_HI = 0, 1000000
SELF_HI = 100000
CPU_HI = 100000
MEM_HI = 1000000
IO_HI = 100000


def cmd_open(sessions, tokens):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    sid = parser.parse_ident(tokens[1])
    name = parser.parse_ident(tokens[2])
    if sid is None or name is None:
        return ["ERR ARGS"]
    if sid in sessions:
        return ["ERR EXISTS"]
    sessions[sid] = store.new_session(sid, name)
    return ["OK OPEN %s %s" % (sid, name)]


def cmd_frame(sessions, tokens):
    if len(tokens) != 6:
        return ["ERR ARGS"]
    sid = parser.parse_ident(tokens[1])
    fid = parser.parse_int(tokens[2], FID_LO, FID_HI)
    pid = parser.parse_int(tokens[3], -1, FID_HI)
    name = parser.parse_ident(tokens[4])
    self_ms = parser.parse_int(tokens[5], 0, SELF_HI)
    if sid is None or fid is None or pid is None or name is None or self_ms is None:
        return ["ERR ARGS"]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    if fid in session["frames"]:
        return ["ERR DUP_FRAME"]
    if pid != -1 and pid not in session["frames"]:
        return ["ERR NO_PARENT"]
    frame = store.make_frame(fid, pid, name, self_ms)
    session["frames"][fid] = frame
    history.record_frame(session, fid)
    return ["OK FRAME %d" % fid]


def cmd_rec(sessions, tokens):
    if len(tokens) != 6:
        return ["ERR ARGS"]
    sid = parser.parse_ident(tokens[1])
    fid = parser.parse_int(tokens[2], FID_LO, FID_HI)
    cpu = parser.parse_int(tokens[3], 0, CPU_HI)
    mem = parser.parse_int(tokens[4], 0, MEM_HI)
    io_ops = parser.parse_int(tokens[5], 0, IO_HI)
    if sid is None or fid is None or cpu is None or mem is None or io_ops is None:
        return ["ERR ARGS"]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    frame = session["frames"].get(fid)
    if frame is None:
        return ["ERR NO_FRAME"]
    before = (frame["cpu_ms"], frame["mem_kb"], frame["io_ops"])
    history.record_rec(session, fid, before)
    frame["cpu_ms"] = before[0] + cpu
    frame["mem_kb"] = before[1] + mem
    frame["io_ops"] = before[2] + io_ops
    return ["OK REC %d %d" % (fid, frame["cpu_ms"])]


def cmd_del(sessions, tokens):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    sid = parser.parse_ident(tokens[1])
    fid = parser.parse_int(tokens[2], FID_LO, FID_HI)
    if sid is None or fid is None:
        return ["ERR ARGS"]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    if fid not in session["frames"]:
        return ["ERR NO_FRAME"]
    doomed = store.subtree_ids(session, fid)
    copies = []
    for each in doomed:
        copies.append(dict(session["frames"][each]))
    history.record_del(session, copies, fid)
    for each in doomed:
        del session["frames"][each]
    return ["OK DEL %d" % len(doomed)]
