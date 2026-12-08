"""Stateful chord mutations, policy checks, and enhancement rules."""

import domain
from lexer import CommandError, parse_beats, parse_quality, parse_root


class OperationEngine:
    """Applies validated mutations and records rollback checkpoints."""

    __slots__ = ("registry", "journal")

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.journal.reset(registry.snapshot())

    def _commit(self, lines):
        self.journal.commit(self.registry.snapshot())
        return lines

    def define(self, cid, root, quality, beats):
        if self.registry.has(cid):
            raise CommandError("ERR DUP_ID")
        chord = self.registry.add(cid, root, quality, beats)
        return self._commit(["OK DEFINE {} {}".format(cid, chord.score())])

    def update(self, cid, field, value):
        if not self.registry.has(cid):
            raise CommandError("ERR NOT_FOUND")
        if field not in ("root", "quality", "beats"):
            raise CommandError("ERR BAD_FIELD")
        if field == "root":
            value = parse_root(value)
        elif field == "quality":
            value = parse_quality(value)
        else:
            value = parse_beats(value)
        chord = self.registry.update(cid, field, value)
        previous = self.registry.previous_root(cid)
        return self._commit(["OK UPDATE {} {}".format(cid, chord.score(previous))])

    def remove(self, cid):
        if not self.registry.has(cid):
            raise CommandError("ERR NOT_FOUND")
        self.registry.remove(cid)
        return self._commit(["OK REMOVE {} {}".format(cid, self.registry.count())])

    def rollback(self, steps):
        count = self.journal.rollback(self.registry, steps)
        if count is None:
            raise CommandError("ERR ROLLBACK_RANGE")
        return ["OK ROLLBACK {} {}".format(steps, count)]

    def suggest(self, cid):
        chord = self.registry.get(cid)
        if chord is None:
            raise CommandError("ERR NOT_FOUND")
        extension = domain.EXTENSION[chord.quality]
        ext_score = domain.TENSION[extension] + chord.beats * 5 + 25
        next_root = domain.ROOTS[(domain.root_index(chord.root) + 4) % 7]
        if chord.quality == "maj":
            sub_quality = "min"
        elif chord.quality == "min":
            sub_quality = "maj"
        else:
            sub_quality = "sus4"
        sub_score = domain.TENSION[sub_quality] + chord.beats * 5 + 40
        inversion = (domain.root_index(chord.root) + chord.beats) % 3
        inv_score = 60 + inversion * 15 + domain.TENSION[chord.quality] // 2
        return [
            "SUGGEST {} EXT {} {}".format(cid, extension, ext_score),
            "SUGGEST {} SUB {} {} {}".format(cid, next_root, sub_quality, sub_score),
            "SUGGEST {} INV {} {}".format(cid, inversion, inv_score),
        ]
