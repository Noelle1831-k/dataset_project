"""Validated state transitions for project, cue, translation, and delete."""

from parser import fail, parse_text, parse_uint, valid_id, valid_lang
from history import record
from ranking import cue_score
from store import MAX_CUES, MAX_TRANS


def new_project(store, tokens):
    if len(tokens) != 5:
        return [fail("SYNTAX")]
    pid, src, dst = tokens[1], tokens[2], tokens[3]
    if not valid_id(pid) or not valid_lang(src) or not valid_lang(dst):
        return [fail("ARG")]
    code, duration = parse_uint(tokens[4], 1, 1000000000)
    if code is not None:
        return [fail(code)]
    if src == dst:
        return [fail("LANG")]
    if store.get(pid) is not None:
        return [fail("EXISTS")]
    project, err = store.create(pid, src, dst, duration)
    if err is not None:
        return [fail(err)]
    return ["OK NEW " + project.pid]


def add_cue(store, tokens):
    if len(tokens) < 5:
        return [fail("SYNTAX")]
    pid = tokens[1]
    if not valid_id(pid):
        return [fail("ARG")]
    project = store.get(pid)
    if project is None:
        return [fail("NO_PROJECT")]
    code, start = parse_uint(tokens[2], 0, project.duration - 1)
    if code is not None:
        return [fail(code)]
    code, end = parse_uint(tokens[3], 1, project.duration)
    if code is not None:
        return [fail(code)]
    if start >= end:
        return [fail("RANGE")]
    text = parse_text(tokens, 4)
    if text is None:
        return [fail("TEXT")]
    if len(project.cues) >= MAX_CUES:
        return [fail("CAPACITY")]
    record(project)
    cue = project.add_cue(start, end, text)
    return ["OK CUE %d %d %d" % (cue.idx, cue.start, cue.end)]


def set_translation(store, tokens):
    if len(tokens) < 5:
        return [fail("SYNTAX")]
    pid = tokens[1]
    if not valid_id(pid):
        return [fail("ARG")]
    project = store.get(pid)
    if project is None:
        return [fail("NO_PROJECT")]
    code, idx = parse_uint(tokens[2], 1, 2147483647)
    if code is not None:
        return [fail(code)]
    lang = tokens[3]
    if not valid_lang(lang):
        return [fail("LANG")]
    text = parse_text(tokens, 4)
    if text is None:
        return [fail("TEXT")]
    cue = project.find(idx)
    if cue is None:
        return [fail("NO_CUE")]
    if lang not in cue.tr and len(cue.tr) >= MAX_TRANS:
        return [fail("CAPACITY")]
    record(project)
    cue.tr[lang] = text
    return ["OK TR %d %s %d" % (idx, lang, cue_score(cue, lang))]


def delete_cue(store, tokens):
    if len(tokens) != 3:
        return [fail("SYNTAX")]
    pid = tokens[1]
    if not valid_id(pid):
        return [fail("ARG")]
    project = store.get(pid)
    if project is None:
        return [fail("NO_PROJECT")]
    code, idx = parse_uint(tokens[2], 1, 2147483647)
    if code is not None:
        return [fail(code)]
    cue = project.find(idx)
    if cue is None:
        return [fail("NO_CUE")]
    record(project)
    project.remove_cue(cue)
    return ["OK DEL %d" % idx]
