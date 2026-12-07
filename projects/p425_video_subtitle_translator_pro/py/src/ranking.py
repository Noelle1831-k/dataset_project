"""Deterministic risk scoring and top-K cue ranking."""

import parser
import store

CPS_BUDGET = 20
RAW_PENALTY = 5


def err(code):
    return ["ERR " + code]


def cue_chars(cue):
    return len(cue.current_text())


def cue_risk(cue):
    chars = cue_chars(cue)
    budget = (cue.duration() * CPS_BUDGET) // 1000
    over = chars - budget
    risk = over if over > 0 else 0
    if cue.status == "raw":
        risk += RAW_PENALTY
    return risk


def run(state, args):
    if len(args) != 2:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    k = parser.parse_int(args[1])
    if k is None:
        return err("NUM")
    if k <= 0 or k > 256:
        return err("RANGE")
    scored = []
    for cue in video.sorted_cues():
        scored.append((cue_risk(cue), cue.start, cue.index, cue))
    scored.sort(key=lambda row: (-row[0], row[1], row[2]))
    kept = scored[:k]
    lines = ["RANK %s %d" % (video.vid, len(kept))]
    pos = 1
    for risk, start, index, cue in kept:
        lines.append("%d %d %d %d %d %d" % (pos, index, risk, cue_chars(cue), start, cue.end))
        pos += 1
    return lines
