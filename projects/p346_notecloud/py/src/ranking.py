"""Deterministic multi-key ranking shared by LIST and TOP."""

from parser import parse_int


def rank_key(note):
    return (-note.score, note.title, note.note_id)


def sort_notes(notes):
    notes.sort(key=rank_key)


def build_ranking(notes, limit):
    sort_notes(notes)
    if limit < len(notes):
        return notes[:limit]
    return notes


def cmd_top(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_int(args[0], 1, 100)
    if limit is None:
        return ["ERR ARG"]
    live = state.alive_notes()
    ranked = build_ranking(live, limit)
    lines = ["TOP %d" % len(ranked)]
    for note in ranked:
        lines.append("%s %d %s %s" % (note.note_id, note.score,
                                      note.title, note.nb_id))
    return lines
