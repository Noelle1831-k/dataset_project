"""Stateful notebook mutations, policy checks and journal wiring."""

from lexer import ProtocolError, int_param, reject_unknown
from domain import (check_name, check_pinned, check_title, check_visibility,
                    check_words, parse_tags)
import lexer

REG_KEYS = ("name", "visibility")
ADD_KEYS = ("nb", "title", "tags", "words", "pinned")
UPD_KEYS = ("note", "title", "tags", "words", "pinned")
RM_KEYS = ("note",)
RB_KEYS = ("steps",)


def need(params, keys):
    """Require the presence of every named parameter."""
    for key in keys:
        if key not in params:
            raise ProtocolError("ARGS")


class OperationEngine:
    """Applies validated commands and records undo information."""

    def __init__(self, reg, journal):
        self.reg = reg
        self.journal = journal

    def run_register(self, params):
        reject_unknown(params, REG_KEYS)
        need(params, REG_KEYS)
        name = check_name(params["name"])
        visibility = check_visibility(params["visibility"])
        if self.reg.name_taken(name):
            raise ProtocolError("DUP_NAME")
        nb = self.reg.add_notebook(name, visibility)
        self.reg.touch()
        self.journal.record({"kind": "add_nb", "nb": nb.id,
                             "seq": self.reg.rev})
        return [nb.summary()]

    def run_add(self, params):
        reject_unknown(params, ADD_KEYS)
        need(params, ("nb", "title", "words"))
        nb_id = lexer.decode_int(params["nb"])
        words = lexer.decode_int(params["words"])
        pinned = int_param(params, "pinned", ADD_KEYS, default=0)
        if self.reg.notebook(nb_id) is None:
            raise ProtocolError("NO_NB")
        title = check_title(params["title"])
        tags = parse_tags(params.get("tags", "-"))
        check_words(words)
        check_pinned(pinned)
        note = self.reg.add_note(nb_id, title, tags, words, pinned)
        self.reg.touch()
        self.journal.record({"kind": "add_note", "note": note.id,
                             "seq": self.reg.rev})
        return ["OK NOTE %d nb=%d title=%s tags=%s words=%d pinned=%d rev=%d"
                % (note.id, note.nb, note.title, note.canonical(),
                   note.words, note.pinned, note.rev)]

    def run_update(self, params):
        reject_unknown(params, UPD_KEYS)
        need(params, ("note",))
        fields = [key for key in ("title", "tags", "words", "pinned")
                  if key in params]
        if not fields:
            raise ProtocolError("ARGS")
        note_id = lexer.decode_int(params["note"])
        words = lexer.decode_int(params["words"]) if "words" in params else None
        pinned = int_param(params, "pinned", UPD_KEYS, default=0) \
            if "pinned" in params else None
        note = self.reg.note(note_id)
        if note is None:
            raise ProtocolError("NO_NOTE")
        title = check_title(params["title"]) if "title" in params else None
        tags = parse_tags(params["tags"]) if "tags" in params else None
        if words is not None:
            check_words(words)
        if pinned is not None:
            check_pinned(pinned)
        before = note.copy()
        if title is not None:
            note.title = title
        if tags is not None:
            note.tags = tags
        if words is not None:
            note.words = words
        if pinned is not None:
            note.pinned = pinned
        note.rev += 1
        self.reg.touch()
        self.journal.record({"kind": "upd_note", "before": before,
                             "seq": self.reg.rev})
        return ["OK UPD %d rev=%d %s" % (note.id, note.rev, note.detail())]

    def run_remove(self, params):
        reject_unknown(params, RM_KEYS)
        need(params, RM_KEYS)
        note_id = lexer.decode_int(params["note"])
        note = self.reg.note(note_id)
        if note is None:
            raise ProtocolError("NO_NOTE")
        snapshot = note.copy()
        self.reg.delete_note(note_id)
        self.reg.touch()
        self.journal.record({"kind": "rm_note", "note": snapshot,
                             "seq": self.reg.rev})
        return ["OK RM %d nb=%d" % (snapshot.id, snapshot.nb)]

    def run_rollback(self, params):
        reject_unknown(params, RB_KEYS)
        need(params, RB_KEYS)
        steps = lexer.decode_int(params["steps"])
        done = self.journal.undo(self.reg, steps)
        self.reg.touch()
        return ["OK RB %d rev=%d" % (done, self.reg.rev)]
