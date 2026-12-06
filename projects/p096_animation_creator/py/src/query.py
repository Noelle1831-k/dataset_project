"""Keyframe interpolation sampling and filtered track listing."""

from parser import is_digit_token, parse_id, parse_frame, kind_code, trunc_div
from analytics import track_motion


def sample_segment(first, second, frame):
    num = frame - first[0]
    den = second[0] - first[0]
    ease = first[3]
    if ease == 0:
        pnum = num
        pden = den
    elif ease == 1:
        pnum = num * num
        pden = den * den
    else:
        pnum = den * den - (den - num) * (den - num)
        pden = den * den
    dx = second[1] - first[1]
    dy = second[2] - first[2]
    x = first[1] + trunc_div(dx * pnum, pden)
    y = first[2] + trunc_div(dy * pnum, pden)
    return x, y


def interpolate(track, frame):
    keys = track.frames
    if len(keys) == 0:
        return None
    last = keys[len(keys) - 1]
    if frame <= keys[0][0]:
        return keys[0][1], keys[0][2]
    if frame >= last[0]:
        return last[1], last[2]
    i = 0
    while i + 1 < len(keys):
        if keys[i][0] <= frame and frame < keys[i + 1][0]:
            return sample_segment(keys[i], keys[i + 1], frame)
        i += 1
    return last[1], last[2]


def cmd_query(store, args):
    if len(args) != 2:
        return "ERR ARG"
    if not is_digit_token(args[0]) or not is_digit_token(args[1]):
        return "ERR TYPE"
    tid = parse_id(args[0])
    frame = parse_frame(args[1])
    if tid is None:
        return "ERR ID"
    if frame is None:
        return "ERR FRAME"
    track = store.find(tid)
    if track is None:
        return "ERR NOTFOUND"
    spot = interpolate(track, frame)
    if spot is None:
        return "ERR NOKEY"
    return "POS %d %d %d %d" % (tid, frame, spot[0], spot[1])


def cmd_list(store, args):
    if len(args) != 1:
        return "ERR ARG"
    want = args[0]
    if want != "-" and kind_code(want) < 0:
        return "ERR KIND"
    picked = []
    for track in store.tracks:
        if want == "-" or track.kind == want:
            picked.append(track)
    picked.sort(key=lambda tr: (tr.name, tr.id))
    lines = ["LIST %s %d" % (want, len(picked))]
    for track in picked:
        lines.append(
            "T %d %s %s %d %d"
            % (track.id, track.name, track.kind, track.key_count(), track_motion(track))
        )
    return "\n".join(lines)
