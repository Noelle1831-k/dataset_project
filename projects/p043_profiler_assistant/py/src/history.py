"""Undo stack: action recording plus inverse state replay."""


def record_frame(session, fid):
    session["undo"].append({"kind": "FRAME", "fid": fid})


def record_rec(session, fid, before):
    session["undo"].append(
        {
            "kind": "REC",
            "fid": fid,
            "cpu": before[0],
            "mem": before[1],
            "io_ops": before[2],
        }
    )


def record_del(session, copies, root):
    session["undo"].append({"kind": "DEL", "frames": copies, "root": root})


def undo_depth(session):
    return len(session["undo"])


def _undo_frame(session, action):
    session["frames"].pop(action["fid"], None)


def _undo_rec(session, action):
    frame = session["frames"].get(action["fid"])
    if frame is None:
        return
    frame["cpu_ms"] = action["cpu"]
    frame["mem_kb"] = action["mem"]
    frame["io_ops"] = action["io_ops"]


def _undo_del(session, action):
    for copy in action["frames"]:
        session["frames"][copy["fid"]] = dict(copy)


def undo_last(session):
    """Replay the newest inverse action; report its kind or None."""
    if len(session["undo"]) == 0:
        return None
    action = session["undo"].pop()
    kind = action["kind"]
    if kind == "FRAME":
        _undo_frame(session, action)
    elif kind == "REC":
        _undo_rec(session, action)
    elif kind == "DEL":
        _undo_del(session, action)
    else:
        return None
    return kind


def cmd_undo(sessions, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    sid = tokens[1]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    kind = undo_last(session)
    if kind is None:
        return ["ERR EMPTY_UNDO"]
    return ["OK UNDO %s" % kind]
