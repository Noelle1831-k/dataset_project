"""Aggregate statistics, median selection and hot-path rollup."""

import store


def sorted_self_values(session):
    values = []
    for fid in store.frame_ids(session):
        values.append(session["frames"][fid]["self_ms"])
    values.sort()
    return values


def median_lower(values):
    if len(values) == 0:
        return 0
    index = (len(values) - 1) // 2
    return values[index]


def cmd_stats(sessions, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    sid = tokens[1]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    count = store.frame_count(session)
    if count == 0:
        return ["STATS 0 0 0 0 0 0 0 0"]
    total = 0
    max_self = 0
    max_depth = 0
    sum_mem = 0
    sum_io = 0
    for fid in store.frame_ids(session):
        frame = session["frames"][fid]
        total += frame["self_ms"]
        if frame["self_ms"] > max_self:
            max_self = frame["self_ms"]
        depth = store.depth_of(session, fid)
        if depth > max_depth:
            max_depth = depth
        sum_mem += frame["mem_kb"]
        sum_io += frame["io_ops"]
    mean = total // count
    median = median_lower(sorted_self_values(session))
    return [
        "STATS %d %d %d %d %d %d %d %d"
        % (count, total, mean, median, max_self, max_depth, sum_mem, sum_io)
    ]


def find_hot(session):
    """Largest inclusive time wins; ties resolve by ascending frame id."""
    best_fid = -1
    best_value = 0
    best_depth = 0
    for fid in store.frame_ids(session):
        value = store.inclusive_ms(session, fid)
        if best_fid == -1:
            best_fid = fid
            best_value = value
            best_depth = store.depth_of(session, fid)
            continue
        if value > best_value:
            best_fid = fid
            best_value = value
            best_depth = store.depth_of(session, fid)
    return (best_fid, best_value, best_depth)


def cmd_hot(sessions, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    sid = tokens[1]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    fid, value, depth = find_hot(session)
    return ["HOT %d %d %d" % (fid, value, depth)]
