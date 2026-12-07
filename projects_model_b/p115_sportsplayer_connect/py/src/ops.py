"""Stateful command operations, policy checks, and match coordination."""

from domain import apply_field, decode_athlete
from lexer import parse_assignment, parse_int
import search
import metrics


class OperationEngine:
    """Routes mutating and querying operations against shared services."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def execute(self, tokens):
        """Return (output lines, stop flag) for one tokenized command."""
        if not tokens:
            return [], False
        cmd = tokens[0].upper()
        if cmd in ("EXIT", "QUIT"):
            return [], True
        if cmd == "REGISTER":
            return self.register(tokens[1:]), False
        if cmd == "UPDATE":
            return self.update(tokens[1:]), False
        if cmd == "REMOVE":
            return self.remove(tokens[1:]), False
        if cmd == "MATCH":
            return self.match(tokens[1:]), False
        if cmd == "FILTER":
            return self.filter(tokens[1:]), False
        if cmd == "ROLLBACK":
            return self.rollback(tokens[1:]), False
        if cmd == "INSPECT":
            return self.inspect(tokens[1:]), False
        if cmd == "STATS":
            return self.stats(tokens[1:]), False
        return ["ERR SYNTAX"], False

    def register(self, args):
        """Validate and insert a fresh athlete profile."""
        athlete, error = decode_athlete(args)
        if error:
            return ["ERR " + error]
        if self.registry.get(athlete.id) is not None:
            return ["ERR EXISTS"]
        self.journal.record(self.registry.snapshot())
        code = self.registry.add(athlete)
        if code:
            return ["ERR " + code]
        return ["OK REGISTER %d %s %s %d %d" % (
            athlete.id, athlete.name, athlete.sport, athlete.skill, athlete.avail
        )]

    def update(self, args):
        """Apply one validated field assignment to an existing athlete."""
        if len(args) != 2:
            return ["ERR SYNTAX"]
        aid = parse_int(args[0], 1, 9999)
        pair = parse_assignment(args[1])
        if aid is None or pair is None:
            return ["ERR ARG"]
        athlete = self.registry.get(aid)
        if athlete is None:
            return ["ERR NOT_FOUND"]
        candidate = athlete.copy()
        error = apply_field(candidate, pair[0], pair[1])
        if error:
            return ["ERR " + error]
        self.journal.record(self.registry.snapshot())
        registry_note = candidate
        athlete.name = registry_note.name
        athlete.sport = registry_note.sport
        athlete.skill = registry_note.skill
        athlete.avail = registry_note.avail
        return ["OK UPDATE %d %s=%s" % (aid, pair[0], pair[1])]

    def remove(self, args):
        """Delete an athlete after capturing rollback state."""
        if len(args) != 1:
            return ["ERR SYNTAX"]
        aid = parse_int(args[0], 1, 9999)
        if aid is None:
            return ["ERR ARG"]
        if self.registry.get(aid) is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.snapshot())
        self.registry.remove(aid)
        return ["OK REMOVE %d" % aid]

    def match(self, args):
        """Pair an athlete with the best available same-sport partner."""
        if len(args) != 1:
            return ["ERR SYNTAX"]
        aid = parse_int(args[0], 1, 9999)
        if aid is None:
            return ["ERR ARG"]
        subject = self.registry.get(aid)
        if subject is None:
            return ["ERR NOT_FOUND"]
        partner, avail_gap, skill_gap = search.best_partner(self.registry, subject)
        if partner is None:
            return ["ERR EMPTY"]
        score = max(0, 1000 - 40 * skill_gap - 8 * avail_gap)
        self.journal.record(self.registry.snapshot())
        subject.matches += 1
        partner.matches += 1
        return ["MATCH %d %d avail_gap=%d skill_gap=%d score=%d" % (
            subject.id, partner.id, avail_gap, skill_gap, score
        )]

    def filter(self, args):
        """Render a filtered, sorted, limited repository view."""
        rows, error = search.filter_rows(self.registry, args)
        if error:
            return ["ERR " + error]
        lines = ["FILTER %d" % len(rows)]
        for athlete in rows:
            lines.append("ROW %d %s %s %d %d %d" % (
                athlete.id, athlete.name, athlete.sport, athlete.skill,
                athlete.avail, athlete.matches
            ))
        return lines

    def rollback(self, args):
        """Replay to a prior snapshot and report remaining history."""
        if len(args) != 1:
            return ["ERR SYNTAX"]
        steps = parse_int(args[0], 1, 1000)
        if steps is None:
            return ["ERR ARG"]
        error = self.journal.rollback(self.registry, steps)
        if error:
            return ["ERR " + error]
        return ["ROLLBACK %d %d" % (steps, self.journal.size())]

    def inspect(self, args):
        """Render one athlete record."""
        if len(args) != 1:
            return ["ERR SYNTAX"]
        aid = parse_int(args[0], 1, 9999)
        if aid is None:
            return ["ERR ARG"]
        athlete = self.registry.get(aid)
        if athlete is None:
            return ["ERR NOT_FOUND"]
        return [athlete.line()]

    def stats(self, args):
        """Render aggregate statistics for the whole registry."""
        if args:
            return ["ERR SYNTAX"]
        return metrics.render_stats(self.registry)
