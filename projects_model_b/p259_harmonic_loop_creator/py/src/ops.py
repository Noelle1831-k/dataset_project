"""Stateful write operations and their domain policy checks."""
from domain import make_chord, make_loop
from lexer import InputError


class OperationEngine:
    """Coordinates repository mutations with journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, loop_id, tempo, key):
        if self.registry.exists(loop_id):
            raise InputError("ERR EXISTS")
        self.registry.insert(make_loop(loop_id, tempo, key))
        return "OK CREATED {} tempo={} key={}".format(loop_id, tempo, key)

    def set_chord(self, loop_id, slot, degree, quality, beats):
        loop = self.registry.get(loop_id)
        if loop is None:
            raise InputError("ERR NOT_FOUND")
        self.journal.record(loop)
        loop["chords"][slot] = make_chord(degree, quality, beats)
        return "OK SET {} slot={} chords={}".format(loop_id, slot, len(loop["chords"]))

    def remove_chord(self, loop_id, slot):
        loop = self.registry.get(loop_id)
        if loop is None:
            raise InputError("ERR NOT_FOUND")
        if slot not in loop["chords"]:
            raise InputError("ERR NOT_FOUND")
        self.journal.record(loop)
        del loop["chords"][slot]
        return "OK REMOVED {} slot={} chords={}".format(loop_id, slot, len(loop["chords"]))

    def rollback(self, loop_id, steps):
        if self.registry.get(loop_id) is None:
            raise InputError("ERR NOT_FOUND")
        snapshot = self.journal.rollback(loop_id, steps)
        self.registry.replace(snapshot)
        return "OK ROLLBACK {} steps={} chords={}".format(
            loop_id, steps, len(snapshot["chords"])
        )

    def remaining_history(self, loop_id):
        return self.journal.depth(loop_id)
