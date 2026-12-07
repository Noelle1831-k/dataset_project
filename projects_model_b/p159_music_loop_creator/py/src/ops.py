"""Stateful mutation operations and their policy validation."""
from domain import (NOTE_MAX, NOTE_MIN, STEPS_MAX, STEPS_MIN, TEMPO_MAX,
                    TEMPO_MIN, VEL_MAX, VEL_MIN, build_loop, resize)
from lexer import RuleError


class OperationEngine:
    """Apply domain mutations to a registry and return canonical confirmations."""

    def __init__(self, registry):
        self.registry = registry

    def define(self, identifier, instrument, tempo, steps):
        """Create an empty loop after domain validation."""
        loop = build_loop(identifier, instrument, tempo, steps)
        self.registry.add(loop)
        return (f"OK DEFINE {loop.id} instrument={loop.instrument} "
                f"tempo={loop.tempo} steps={loop.steps} hits=0")

    def place(self, identifier, step, note, vel):
        """Write or overwrite one grid cell."""
        loop = self.registry.get(identifier)
        if not 0 <= step < loop.steps:
            raise RuleError("RANGE")
        if not NOTE_MIN <= note <= NOTE_MAX:
            raise RuleError("RANGE")
        if not VEL_MIN <= vel <= VEL_MAX:
            raise RuleError("RANGE")
        loop.notes[step] = note
        loop.vels[step] = vel
        return (f"OK PLACE {loop.id} step={step} note={note} vel={vel} "
                f"hits={loop.hits()}")

    def clear(self, identifier, step):
        """Empty one cell; clearing an empty cell is idempotent."""
        loop = self.registry.get(identifier)
        if not 0 <= step < loop.steps:
            raise RuleError("RANGE")
        loop.notes[step] = -1
        loop.vels[step] = 0
        return f"OK CLEAR {loop.id} step={step} hits={loop.hits()}"

    def update(self, identifier, tempo=None, steps=None):
        """Change tempo and/or length, preserving cells inside the new grid."""
        loop = self.registry.get(identifier)
        if tempo is None and steps is None:
            raise RuleError("ARG")
        next_tempo = loop.tempo if tempo is None else tempo
        next_steps = loop.steps if steps is None else steps
        if not TEMPO_MIN <= next_tempo <= TEMPO_MAX:
            raise RuleError("RANGE")
        if not STEPS_MIN <= next_steps <= STEPS_MAX or next_steps % 4 != 0:
            raise RuleError("RANGE")
        resize(loop, next_tempo, next_steps)
        return (f"OK UPDATE {loop.id} tempo={loop.tempo} steps={loop.steps} "
                f"hits={loop.hits()}")
