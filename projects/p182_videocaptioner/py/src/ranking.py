"""Deterministic multi-key ranking of caption segments."""

import parser
import store


def word_count(text):
    count = 0
    for _word in text.split():
        count += 1
    return count


def segment_score(seg):
    span = seg.end - seg.start
    return span * (word_count(seg.text) + 1)


def rank_segments(segments, limit):
    scored = []
    for seg in segments:
        scored.append((segment_score(seg), seg))
    scored.sort(key=lambda pair: (-pair[0], pair[1].start, pair[1].sid))
    if limit > len(scored):
        limit = len(scored)
    return scored[:limit]


def handle_rank(st, rest):
    parts = rest.split()
    if len(parts) != 2:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    video = store.get_video(st, vid) if vid is not None else None
    if video is None:
        return ["ERR NOVID"]
    limit = parser.parse_int(parts[1])
    if limit is None or limit < 1:
        return ["ERR ARGS"]
    chosen = rank_segments(store.sorted_segments(video), limit)
    lines = ["OK RANK %d" % len(chosen)]
    position = 1
    for score, seg in chosen:
        lines.append("TOP %d %d %d" % (position, seg.sid, score))
        position += 1
    return lines
