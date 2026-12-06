import parser


def segment_key(seg):
    return (seg.start, seg.end, seg.sid)


def sort_segments(segs):
    ordered = []
    for seg in segs:
        ordered.append(seg)
    ordered.sort(key=segment_key)
    return ordered


def format_segment(seg):
    dur = seg.end - seg.start
    return ("SEG " + str(seg.sid) + " " + seg.action + " " + seg.obj + " "
            + str(seg.count) + " " + str(seg.start) + " " + str(seg.end)
            + " " + str(dur))


def list_lines(video):
    lines = []
    for seg in sort_segments(video.segs):
        lines.append(format_segment(seg))
    lines.append("END " + str(len(lines)))
    return lines


def handle_list(st, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    vid = tokens[1]
    if not parser.valid_name(vid):
        return "ERR ARGS"
    video = st.find(vid)
    if video is None:
        return "ERR NO_VID"
    return "\n".join(list_lines(video))


def select_by_predicate(videos, predicate):
    picked = []
    for video in videos:
        if predicate(video):
            picked.append(video)
    return picked
