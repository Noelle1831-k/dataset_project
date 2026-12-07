"""Create/update/delete transitions plus the caption generation trigger."""

import parser
import ranking
from store import MAX_SEGMENTS, Video


def error(code):
    return ["ERR " + code]


def handle_add(store, args):
    if len(args) != 4:
        return error("SYNTAX")
    vid, dur_tok, lang, base_tok = args
    if not parser.valid_id(vid):
        return error("ID")
    if not parser.valid_lang(lang):
        return error("LANG")
    dur = parser.parse_int(dur_tok)
    if dur is None:
        return error("SYNTAX")
    if dur < parser.DUR_MIN or dur > parser.DUR_MAX:
        return error("RANGE")
    base = parser.parse_int(base_tok)
    if base is None:
        return error("SYNTAX")
    if base < parser.BASE_MIN or base > parser.BASE_MAX:
        return error("RANGE")
    if store.has(vid):
        return error("DUP_ID")
    if store.at_capacity():
        return error("CAPACITY")
    store.put(Video(vid, dur, lang, base))
    return ["OK ADD " + vid]


def handle_seg(store, args):
    if len(args) < 4:
        return error("SYNTAX")
    vid = args[0]
    video = store.get(vid)
    if video is None:
        return error("UNKNOWN_VIDEO")
    if video.generated:
        return error("STATE")
    if len(video.segs) >= MAX_SEGMENTS:
        return error("CAPACITY")
    start = parser.parse_int(args[1])
    end = parser.parse_int(args[2])
    if start is None or end is None:
        return error("SYNTAX")
    if start < 0 or end > video.dur:
        return error("RANGE")
    if end - start < parser.SEG_MIN_MS:
        return error("RANGE")
    text = parser.parse_words(args[3:])
    if text is None:
        return error("TEXT")
    for seg in video.segs:
        if start < seg["end"] and end > seg["start"]:
            return error("OVERLAP")
    video.segs.append({"start": start, "end": end, "text": text})
    video.segs = video.sorted_segs()
    return [f"OK SEG {vid} {len(video.segs)}"]


def handle_gen(store, args):
    if len(args) != 1:
        return error("SYNTAX")
    video = store.get(args[0])
    if video is None:
        return error("UNKNOWN_VIDEO")
    if not video.segs:
        return error("STATE")
    if video.generated:
        return error("STATE")
    cues, score, lines = ranking.build_captions(video)
    video.cues = cues
    video.score = score
    video.lines = lines
    video.generated = True
    out = [f"OK GEN {video.vid} {video.seg_count()} {lines} {score}"]
    for cue in cues:
        out.append(f"CUE {cue['seg']} {cue['start']} {cue['end']} {cue['line']} {cue['text']}")
    return out


def handle_del(store, args):
    if len(args) != 1:
        return error("SYNTAX")
    vid = args[0]
    if not store.has(vid):
        return error("UNKNOWN_VIDEO")
    store.drop(vid)
    return ["OK DEL " + vid]


MUTATING = ("ADD", "SEG", "GEN", "DEL")


def apply(store, history, cmd, args):
    """Snapshot, mutate, and drop the snapshot when validation failed."""
    history.push(store)
    if cmd == "ADD":
        rows = handle_add(store, args)
    elif cmd == "SEG":
        rows = handle_seg(store, args)
    elif cmd == "GEN":
        rows = handle_gen(store, args)
    else:
        rows = handle_del(store, args)
    if rows and rows[0].startswith("ERR"):
        history.discard()
    return rows
