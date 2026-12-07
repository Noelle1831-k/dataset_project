"""Filtered notebook listings with deterministic ranked output."""

import ranking
from parser import is_ident, parse_int


def cmd_list(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    nb_id = args[0]
    min_score = parse_int(args[1], 0, 1000)
    if not is_ident(nb_id) or min_score is None:
        return ["ERR ARG"]
    notebook = state.get_notebook(nb_id)
    if notebook is None:
        return ["ERR NOENT"]
    matches = []
    for note in state.alive_notes():
        if note.nb_id == nb_id and note.score >= min_score:
            matches.append(note)
    ranking.sort_notes(matches)
    lines = ["LIST %d" % len(matches)]
    for note in matches:
        lines.append("%s %d %d %s %d" % (note.note_id, note.score,
                                         note.body_len, note.title, len(note.tags)))
    return lines
