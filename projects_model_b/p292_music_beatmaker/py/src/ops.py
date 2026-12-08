"""Stateful beat-grid operations and dense-pattern alert policy."""

from domain import Config, build_pattern, validated_step
from lexer import InputError, as_choice, as_int, as_word
from registry import Repository


class OperationEngine:
    """Apply validated commands to the repository and journal."""

    def __init__(self, repo, config, journal):
        self.repo = repo
        self.config = config
        self.journal = journal

    def define(self, fields):
        """Create an empty pattern after checking uniqueness."""
        ident = as_word(fields, "id")
        sound = as_choice(fields, "sound", ("kick", "snare", "hat", "clap", "tom"))
        steps = as_int(fields, "steps", 8, 64)
        velocity = as_int(fields, "velocity", 1, 127, required=False)
        pattern = build_pattern(ident, sound, steps, 100 if velocity is None else velocity)
        self.repo.add(pattern)
        self.repo.record_change()
        self.journal.record(self.repo, self.config, "DEFINE " + ident)
        return ["OK DEFINE id={} sound={} steps={}".format(ident, sound, steps)]

    def place(self, fields):
        """Place or replace a velocity cell and emit a dense-grid alert."""
        ident = as_word(fields, "id")
        pattern = self.repo.get(ident)
        step = validated_step(pattern, as_int(fields, "step", 0, pattern.steps - 1))
        velocity = as_int(fields, "velocity", 1, 127, required=False)
        value = pattern.default_velocity if velocity is None else velocity
        before = pattern.hits()
        pattern.place(step, value)
        threshold = (pattern.steps + 1) // 2
        self.repo.record_change()
        self.repo.record_placement()
        self.journal.record(self.repo, self.config, "PLACE " + ident)
        lines = ["OK PLACE id={} step={} velocity={} hits={}".format(
            ident, step, value, pattern.hits())]
        if before < threshold <= pattern.hits():
            lines.append("ALERT DENSE id={} hits={} threshold={}".format(
                ident, pattern.hits(), threshold))
        return lines

    def remove(self, fields):
        """Clear one occupied cell."""
        ident = as_word(fields, "id")
        pattern = self.repo.get(ident)
        step = validated_step(pattern, as_int(fields, "step", 0, pattern.steps - 1))
        pattern.clear(step)
        self.repo.record_change()
        self.journal.record(self.repo, self.config, "REMOVE " + ident)
        return ["OK REMOVE id={} step={} hits={}".format(ident, step, pattern.hits())]

    def configure(self, fields):
        """Replace all three global groove settings atomically."""
        config = Config(
            bpm=as_int(fields, "bpm", 40, 240),
            swing=as_int(fields, "swing", 0, 100),
            quantize=as_int(fields, "quantize", 0, 8),
        )
        if config.quantize not in (0, 1, 2, 4, 8):
            raise InputError("BAD_CHOICE", "invalid quantize")
        self.config = config
        self.repo.record_change()
        self.journal.record(self.repo, self.config, "CONFIG")
        return ["OK CONFIG " + config.render()]

    def rollback(self, fields):
        """Restore a prior snapshot; the rollback itself is not journaled."""
        count = as_int(fields, "count", 0, 100000)
        restored = self.journal.rollback(count)
        if restored is None:
            return ["OK ROLLBACK count=0 history={}".format(self.journal.depth())]
        self.repo, self.config = restored
        return ["OK ROLLBACK count={} history={}".format(count, self.journal.depth())]
