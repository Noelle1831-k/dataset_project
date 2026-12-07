"""Range scans and cue listing for the subtitle workspace."""

import parser
import store


def err(code):
    return ["ERR " + code]


def cue_line(cue):
    return "%d %d %d %s %s" % (cue.index, cue.start, cue.end, cue.status, cue.current_text())


def intersects(cue, low, high):
    if cue.start > high:
        return False
    if cue.end < low:
        return False
    return True


def run(state, args):
    if len(args) != 3:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    low = parser.parse_int(args[1])
    high = parser.parse_int(args[2])
    if low is None or high is None:
        return err("NUM")
    if low < 0 or high < 0 or low > high:
        return err("RANGE")
    hits = []
    for cue in video.sorted_cues():
        if intersects(cue, low, high):
            hits.append(cue)
    lines = ["QUERY %s %d" % (video.vid, len(hits))]
    for cue in hits:
        lines.append(cue_line(cue))
    return lines
