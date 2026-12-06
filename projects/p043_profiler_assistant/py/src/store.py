"""Entity containers and call-tree traversal for profiling sessions."""


def make_frame(fid, pid, name, self_ms):
    return {
        "fid": fid,
        "pid": pid,
        "name": name,
        "self_ms": self_ms,
        "cpu_ms": 0,
        "mem_kb": 0,
        "io_ops": 0,
    }


def new_session(sid, name):
    return {"sid": sid, "name": name, "frames": {}, "undo": []}


def get_session(sessions, sid):
    return sessions.get(sid)


def get_frame(session, fid):
    return session["frames"].get(fid)


def frame_count(session):
    return len(session["frames"])


def frame_ids(session):
    return sorted(session["frames"].keys())


def children_of(session, pid):
    rows = []
    for fid in session["frames"]:
        if session["frames"][fid]["pid"] == pid:
            rows.append(fid)
    rows.sort()
    return rows


def subtree_ids(session, fid):
    """Collect the frame plus every descendant using an explicit queue."""
    if fid not in session["frames"]:
        return []
    queue = [fid]
    found = []
    while queue:
        cur = queue.pop(0)
        found.append(cur)
        kids = children_of(session, cur)
        for kid in kids:
            queue.append(kid)
    return found


def depth_of(session, fid):
    frames = session["frames"]
    depth = 0
    cur = fid
    guard = 0
    limit = len(frames) + 1
    while cur != -1 and guard <= limit:
        if cur not in frames:
            break
        depth += 1
        cur = frames[cur]["pid"]
        guard += 1
    return depth


def inclusive_ms(session, fid):
    frames = session["frames"]
    total = 0
    cur = fid
    guard = 0
    limit = len(frames) + 1
    while cur != -1 and guard <= limit:
        node = frames.get(cur)
        if node is None:
            break
        total += node["self_ms"]
        cur = node["pid"]
        guard += 1
    return total


def metric_value(session, frame, metric):
    if metric == "self":
        return frame["self_ms"]
    if metric == "cpu":
        return frame["cpu_ms"]
    if metric == "mem":
        return frame["mem_kb"]
    if metric == "io":
        return frame["io_ops"]
    if metric == "inclusive":
        return inclusive_ms(session, frame["fid"])
    return None
