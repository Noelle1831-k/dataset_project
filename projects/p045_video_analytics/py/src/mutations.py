import history
import parser
import store


def handle_addvid(st, tokens):
    if len(tokens) != 5:
        return "ERR ARGS"
    vid = tokens[1]
    camera = tokens[2]
    kind = parser.parse_kind(tokens[3])
    duration = parser.parse_range(tokens[4], 1, 86400000)
    if not parser.valid_name(vid) or not parser.valid_name(camera):
        return "ERR ARGS"
    if kind is None or duration is None:
        return "ERR ARGS"
    if st.exists(vid):
        return "ERR DUP_VID"
    video = store.Video(vid, camera, kind, duration)
    st.insert(video)
    history.record_mutation(st, "ADDVID", vid, False, None)
    return "OK ADDVID " + vid


def handle_addseg(st, tokens):
    if len(tokens) != 7:
        return "ERR ARGS"
    vid = tokens[1]
    action = tokens[2]
    obj = tokens[3]
    count = parser.parse_range(tokens[4], 1, 1000)
    start = parser.parse_range(tokens[5], 0, 86400000)
    end = parser.parse_range(tokens[6], 0, 86400000)
    if not parser.valid_name(vid):
        return "ERR ARGS"
    if not parser.valid_name(action) or not parser.valid_name(obj):
        return "ERR ARGS"
    if count is None or start is None or end is None:
        return "ERR ARGS"
    video = st.find(vid)
    if video is None:
        return "ERR NO_VID"
    if start >= end or end > video.duration:
        return "ERR RANGE"
    snapshot = store.clone_video(video)
    sid = st.allocate_sid()
    video.segs.append(store.make_segment(sid, action, obj, count, start, end))
    history.record_mutation(st, "ADDSEG", vid, True, snapshot)
    return "OK SEG " + str(sid)


def handle_move(st, tokens):
    if len(tokens) != 4:
        return "ERR ARGS"
    vid = tokens[1]
    dx = parser.parse_range(tokens[2], -100000, 100000)
    dy = parser.parse_range(tokens[3], -100000, 100000)
    if not parser.valid_name(vid):
        return "ERR ARGS"
    if dx is None or dy is None:
        return "ERR ARGS"
    video = st.find(vid)
    if video is None:
        return "ERR NO_VID"
    snapshot = store.clone_video(video)
    path = abs(dx) + abs(dy)
    video.path = video.path + path
    video.posx = video.posx + dx
    video.posy = video.posy + dy
    video.moves = video.moves + 1
    history.record_mutation(st, "MOVE", vid, True, snapshot)
    return "OK MOVE " + vid + " " + str(video.path) + " " + str(video.posx) + " " + str(video.posy)


def handle_delvid(st, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    vid = tokens[1]
    if not parser.valid_name(vid):
        return "ERR ARGS"
    video = st.find(vid)
    if video is None:
        return "ERR NO_VID"
    snapshot = store.clone_video(video)
    removed = video.segment_count()
    st.remove(vid)
    history.record_mutation(st, "DELVID", vid, True, snapshot)
    return "OK DEL " + vid + " " + str(removed)


def handle_undo(st, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    n = parser.parse_range(tokens[1], 1, 100000)
    if n is None:
        return "ERR ARGS"
    applied = history.apply_undo(st, n)
    return "OK UNDO " + str(applied)


def dispatch_mutation(st, tokens):
    command = tokens[0]
    if command == "ADDVID":
        return handle_addvid(st, tokens)
    if command == "ADDSEG":
        return handle_addseg(st, tokens)
    if command == "MOVE":
        return handle_move(st, tokens)
    if command == "DELVID":
        return handle_delvid(st, tokens)
    if command == "UNDO":
        return handle_undo(st, tokens)
    return None
