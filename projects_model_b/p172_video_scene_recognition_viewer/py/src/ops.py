"""Stateful scene mutations and policy validation."""

import domain
import lexer
import metrics


class OperationEngine:
    """Apply commands that change registry contents."""

    MUTATIONS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK"}

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def handle(self, command, tokens):
        """Return (ok, output_line) for a mutating command."""
        fields = lexer.parse_fields(tokens)
        if fields is None:
            return False, "ERR SYNTAX"
        if command == "REGISTER":
            return self._register(fields)
        if command == "UPDATE":
            return self._update(fields)
        if command == "REMOVE":
            return self._remove(fields)
        if command == "ROLLBACK":
            return self._rollback(fields)
        return False, "ERR CMD"

    def _register(self, fields):
        wanted = {"id", "start", "end", "score", "label"}
        if not lexer.no_extra_fields(fields, wanted) or set(fields) != wanted:
            return False, "ERR ARG"
        ident = fields["id"]
        if not lexer.valid_ident(ident, 32) or not lexer.valid_ident(fields["label"], 24):
            return False, "ERR ARG"
        start = lexer.parse_bounded(fields["start"], domain.MIN_START, domain.MAX_END)
        end = lexer.parse_bounded(fields["end"], domain.MIN_START, domain.MAX_END)
        score = lexer.parse_bounded(fields["score"], domain.MIN_SCORE, domain.MAX_SCORE)
        if start is None or end is None or score is None:
            return False, "ERR ARG"
        scene = domain.build_scene(ident, start, end, score, fields["label"])
        if domain.validate_scene(scene) is not None:
            return False, "ERR RANGE"
        if self.registry.get(ident) is not None:
            return False, "ERR DUP"
        self.journal.record("REGISTER", self.registry)
        self.registry.add(scene)
        return True, metrics.render_scene("OK REGISTER", scene)

    def _update(self, fields):
        allowed = {"id", "start", "end", "score", "label"}
        if not lexer.no_extra_fields(fields, allowed) or "id" not in fields:
            return False, "ERR ARG"
        if len(fields) == 1:
            return False, "ERR ARG"
        ident = fields["id"]
        if not lexer.valid_ident(ident, 32):
            return False, "ERR ARG"
        old = self.registry.get(ident)
        if old is None:
            return False, "ERR NOTFOUND"
        start = old.start
        end = old.end
        score = old.score
        label = old.label
        if "start" in fields:
            start = lexer.parse_bounded(fields["start"], domain.MIN_START, domain.MAX_END)
        if "end" in fields:
            end = lexer.parse_bounded(fields["end"], domain.MIN_START, domain.MAX_END)
        if "score" in fields:
            score = lexer.parse_bounded(fields["score"], domain.MIN_SCORE, domain.MAX_SCORE)
        if "label" in fields:
            label = fields["label"]
        if start is None or end is None or score is None or not lexer.valid_ident(label, 24):
            return False, "ERR ARG"
        scene = domain.build_scene(ident, start, end, score, label)
        if domain.validate_scene(scene) is not None:
            return False, "ERR RANGE"
        self.journal.record("UPDATE", self.registry)
        self.registry.replace(scene)
        return True, metrics.render_scene("OK UPDATE", scene)

    def _remove(self, fields):
        if set(fields) != {"id"} or not lexer.valid_ident(fields["id"], 32):
            return False, "ERR ARG"
        ident = fields["id"]
        if self.registry.get(ident) is None:
            return False, "ERR NOTFOUND"
        self.journal.record("REMOVE", self.registry)
        self.registry.remove(ident)
        return True, "OK REMOVE id=" + ident

    def _rollback(self, fields):
        if set(fields) != {"n"}:
            return False, "ERR ARG"
        steps = lexer.parse_bounded(fields["n"], 0, 1_000_000)
        if steps is None:
            return False, "ERR ARG"
        applied = self.journal.rewind(self.registry, steps)
        return True, "OK ROLLBACK applied={} history={}".format(applied, self.journal.depth())
