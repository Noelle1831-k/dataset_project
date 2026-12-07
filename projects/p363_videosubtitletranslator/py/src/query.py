"""Time-window filtering and formatted ranked cue review."""

from parser import fail, parse_uint, valid_id, valid_lang
from ranking import cue_score, rank_cues


def view(store, tokens):
    if len(tokens) != 6:
        return [fail("SYNTAX")]
    pid = tokens[1]
    if not valid_id(pid):
        return [fail("ARG")]
    project = store.get(pid)
    if project is None:
        return [fail("NO_PROJECT")]
    lang = tokens[2]
    if not valid_lang(lang):
        return [fail("LANG")]
    code, start = parse_uint(tokens[3], 0, 1000000000)
    if code is not None:
        return [fail(code)]
    code, end = parse_uint(tokens[4], 0, 1000000000)
    if code is not None:
        return [fail(code)]
    if start >= end:
        return [fail("RANGE")]
    code, limit = parse_uint(tokens[5], 1, 20)
    if code is not None:
        return [fail(code)]
    matched = [c for c in project.cues if c.start < end and c.end > start]
    chosen = rank_cues(matched, lang, limit)
    lines = ["VIEW %d %d" % (len(matched), len(chosen))]
    for cue in chosen:
        text = cue.translation(lang)
        if text is None:
            text = cue.text
        lines.append("ROW %d %d %d %d %s" % (cue.idx, cue.start, cue.end, cue_score(cue, lang), text))
    return lines
