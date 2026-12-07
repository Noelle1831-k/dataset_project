"""State transitions for videos, caption segments and style settings."""

import history
import parser
import store


def handle_video(st, rest):
    parts = rest.split(None, 2)
    if len(parts) != 3:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    title = parser.parse_name(parts[1])
    duration = parser.parse_duration(parts[2])
    if vid is None or title is None:
        return ["ERR ID"]
    if duration is None:
        return ["ERR DUR"]
    if store.get_video(st, vid) is not None:
        return ["ERR DUP"]
    if len(st["order"]) >= store.MAX_VIDEOS:
        return ["ERR FULL"]
    store.add_video(st, store.Video(vid, title, duration))
    history.push_video(st, vid)
    return ["OK VIDEO %s %d" % (vid, duration)]


def handle_cap(st, rest):
    parts = rest.split(None, 3)
    if len(parts) != 4:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    video = store.get_video(st, vid) if vid is not None else None
    if video is None:
        return ["ERR NOVID"]
    span = parser.parse_range(parts[1], parts[2], video.duration)
    if span is None:
        return ["ERR RANGE"]
    text = parser.clean_text(parts[3])
    if text is None:
        return ["ERR TEXT"]
    if st["seg_count"] >= store.MAX_SEGS:
        return ["ERR FULL"]
    seg = store.Segment(st["next_sid"], video.vid, span[0], span[1], text)
    st["next_sid"] += 1
    store.insert_segment(st, seg)
    history.push_cap(st, seg.sid)
    return ["OK CAP %d %d %d" % (seg.sid, seg.start, seg.end)]


def handle_drop(st, rest):
    parts = rest.split()
    if len(parts) != 1:
        return ["ERR ARGS"]
    sid = parser.parse_int(parts[0])
    if sid is None or sid <= 0:
        return ["ERR ARGS"]
    seg = store.remove_segment(st, sid)
    if seg is None:
        return ["ERR NOSEG"]
    history.push_drop(st, seg)
    return ["OK DROP %d" % sid]


def handle_style(st, rest):
    parts = rest.split()
    if len(parts) != 4:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    video = store.get_video(st, vid) if vid is not None else None
    if video is None:
        return ["ERR NOVID"]
    font = parser.parse_style_token(parts[1])
    size = parser.parse_int(parts[2])
    color = parser.parse_style_token(parts[3])
    if font is None or color is None:
        return ["ERR ID"]
    if size is None or size < parser.MIN_SIZE or size > parser.MAX_SIZE:
        return ["ERR ARGS"]
    history.push_style(st, vid, video.font, video.size, video.color)
    video.font = font
    video.size = size
    video.color = color
    return ["OK STYLE %s %d %s" % (font, size, color)]
