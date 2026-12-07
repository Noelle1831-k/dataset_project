"""Command router and stdin -> stdout engine loop."""

import sys

import domain
import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Registry

ENLIST_KEYS = ("id", "rifle", "skill", "stealth", "range")
LOADOUT_KEYS = ("id", "rifle", "skill", "stealth", "range")
FILTER_KEYS = ("status", "min_skill", "sort", "limit")


class CliEngine:
    """Table-driven dispatcher holding one registry, engine and journal."""

    def __init__(self):
        self.registry = Registry()
        self.engine = OperationEngine(self.registry)
        self.journal = JournalLog()

    def reject(self, code):
        """Uniform error emission."""
        return ["ERR %s" % code]

    def check_keys(self, fields, allowed):
        """Verify every decoded key is permitted."""
        for key in fields:
            if key not in allowed:
                return False
        return True

    def handle_enlist(self, fields):
        """ENLIST: create an operative with a full loadout."""
        for key in ENLIST_KEYS:
            if key not in fields:
                return self.reject("BAD_ARG")
        if not self.check_keys(fields, ENLIST_KEYS):
            return self.reject("BAD_ARG")
        ident = fields["id"]
        if not lexer.is_identifier(ident):
            return self.reject("BAD_ARG")
        if not domain.rifle_is_valid(fields["rifle"]):
            return self.reject("UNKNOWN_RIFLE")
        skill = lexer.bounded_int(fields["skill"], lexer.MIN_SKILL,
                                  lexer.MAX_SKILL)
        stealth = lexer.bounded_int(fields["stealth"], lexer.MIN_STEALTH,
                                    lexer.MAX_STEALTH)
        rng = lexer.bounded_int(fields["range"], lexer.MIN_RANGE,
                                lexer.MAX_RANGE)
        if skill is None or stealth is None or rng is None:
            return self.reject("BAD_ARG")
        fields = {"rifle": fields["rifle"], "skill": skill,
                  "stealth": stealth, "range": rng}
        operative = domain.build_operative(fields, ident)
        if operative is None:
            return self.reject("BAD_ARG")
        result = self.engine.enlist(operative)
        if result[0] != "OK":
            return self.reject(result[1])
        self.journal.record("ENLIST", ident)
        return ["OK ENLIST %s" % ident]

    def handle_loadout(self, fields):
        """LOADOUT: patch a READY operative's equipment."""
        if "id" not in fields:
            return self.reject("BAD_ARG")
        if not self.check_keys(fields, LOADOUT_KEYS):
            return self.reject("BAD_ARG")
        ident = fields["id"]
        if not lexer.is_identifier(ident):
            return self.reject("BAD_ARG")
        updates = {}
        if "rifle" in fields:
            if not domain.rifle_is_valid(fields["rifle"]):
                return self.reject("UNKNOWN_RIFLE")
            updates["rifle"] = fields["rifle"]
        if "skill" in fields:
            value = lexer.bounded_int(fields["skill"], lexer.MIN_SKILL,
                                      lexer.MAX_SKILL)
            if value is None:
                return self.reject("BAD_ARG")
            updates["skill"] = value
        if "stealth" in fields:
            value = lexer.bounded_int(fields["stealth"], lexer.MIN_STEALTH,
                                       lexer.MAX_STEALTH)
            if value is None:
                return self.reject("BAD_ARG")
            updates["stealth"] = value
        if "range" in fields:
            value = lexer.bounded_int(fields["range"], lexer.MIN_RANGE,
                                       lexer.MAX_RANGE)
            if value is None:
                return self.reject("BAD_ARG")
            updates["range"] = value
        if not updates:
            return self.reject("BAD_ARG")
        operative = self.registry.get(ident)
        result = self.engine.reload(operative, updates)
        if result[0] != "OK":
            return self.reject(result[1])
        self.journal.record("LOADOUT", ident)
        return ["OK LOADOUT %s" % ident]

    def handle_engage(self, fields):
        """ENGAGE: fire one deterministic shot at a distance."""
        if "id" not in fields or "distance" not in fields:
            return self.reject("BAD_ARG")
        if not self.check_keys(fields, ("id", "distance")):
            return self.reject("BAD_ARG")
        ident = fields["id"]
        if not lexer.is_identifier(ident):
            return self.reject("BAD_ARG")
        distance = lexer.bounded_int(fields["distance"], lexer.MIN_DISTANCE,
                                     lexer.MAX_DISTANCE)
        if distance is None:
            return self.reject("BAD_ARG")
        operative = self.registry.get(ident)
        result = self.engine.engage(operative, distance)
        if result[0] != "OK":
            return self.reject(result[1])
        self.journal.record("ENGAGE", ident)
        return [metrics.render_engage(result[2], result[3],
                                      result[4], result[5])]

    def handle_standdown(self, fields):
        """STANDDOWN: recycle a deployed operative back to READY."""
        if "id" not in fields:
            return self.reject("BAD_ARG")
        if not self.check_keys(fields, ("id",)):
            return self.reject("BAD_ARG")
        ident = fields["id"]
        if not lexer.is_identifier(ident):
            return self.reject("BAD_ARG")
        result = self.engine.standdown(self.registry.get(ident))
        if result[0] != "OK":
            return self.reject(result[1])
        self.journal.record("STANDDOWN", ident)
        return ["OK STANDDOWN %s shots=%d hits=%d"
                % (result[2], result[3], result[4])]

    def handle_query(self, fields):
        """QUERY: report one operative's current record."""
        if "id" not in fields:
            return self.reject("BAD_ARG")
        if not self.check_keys(fields, ("id",)):
            return self.reject("BAD_ARG")
        ident = fields["id"]
        if not lexer.is_identifier(ident):
            return self.reject("BAD_ARG")
        operative = self.registry.get(ident)
        if operative is None:
            return self.reject("NOT_FOUND")
        self.journal.record("QUERY", ident)
        return [metrics.render_query(operative)]

    def handle_replay(self, fields):
        """REPLAY: emit the tail of the transaction journal."""
        if "steps" not in fields:
            return self.reject("BAD_ARG")
        if not self.check_keys(fields, ("steps",)):
            return self.reject("BAD_ARG")
        steps = lexer.bounded_int(fields["steps"], 1, lexer.MAX_STEPS)
        if steps is None:
            return self.reject("BAD_ARG")
        entries = self.journal.tail(steps)
        if not entries:
            return self.reject("EMPTY")
        lines = metrics.render_history(entries)
        lines.append("OK REPLAY %d" % len(entries))
        self.journal.record("REPLAY", str(steps))
        return lines

    def handle_filter(self, fields):
        """FILTER: predicate scan with deterministic ordering and limit."""
        if "status" not in fields:
            return self.reject("BAD_ARG")
        if not self.check_keys(fields, FILTER_KEYS):
            return self.reject("BAD_ARG")
        status = fields["status"].upper()
        if not search.status_is_valid(status):
            return self.reject("BAD_ARG")
        min_skill = 0
        if "min_skill" in fields:
            min_skill = lexer.bounded_int(fields["min_skill"], 0, 100)
            if min_skill is None:
                return self.reject("BAD_ARG")
        sort_key = "id"
        if "sort" in fields:
            sort_key = fields["sort"].lower()
            if sort_key not in ("skill", "score", "id"):
                return self.reject("BAD_ARG")
        limit = None
        if "limit" in fields:
            limit = lexer.bounded_int(fields["limit"], 1, 500)
            if limit is None:
                return self.reject("BAD_ARG")
        rows = search.select_rows(self.registry, status, min_skill,
                                  sort_key, limit)
        lines = [metrics.render_row(row) for row in rows]
        lines.append(metrics.render_filter_result(rows))
        self.journal.record("FILTER", status)
        return lines

    def handle_stats(self, fields):
        """STATS: roll up squad-wide integer statistics."""
        if fields:
            return self.reject("BAD_ARG")
        summary = metrics.compute_summary(self.registry)
        self.journal.record("STATS", "-")
        return [metrics.render_stats(summary)]

    def handle_exit(self, fields):
        """EXIT/QUIT: request loop termination."""
        return ["__STOP__"]

    def dispatch(self, tokens):
        """Route one tokenized line to its handler."""
        command = lexer.canonical_command(tokens)
        if command is None:
            return []
        if lexer.is_terminator(tokens):
            return self.handle_exit({})
        handler = self.HANDLERS.get(command)
        if handler is None:
            return self.reject("UNKNOWN_CMD")
        fields = lexer.decode_fields(tokens[1:])
        if fields is None:
            return self.reject("BAD_ARG")
        return handler(self, fields)

    HANDLERS = {
        "ENLIST": handle_enlist,
        "LOADOUT": handle_loadout,
        "ENGAGE": handle_engage,
        "STANDDOWN": handle_standdown,
        "REPLAY": handle_replay,
        "QUERY": handle_query,
        "FILTER": handle_filter,
        "STATS": handle_stats,
    }


def run_stream(stream):
    """Consume the line protocol until EXIT, QUIT, or EOF."""
    engine = CliEngine()
    for raw in stream:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        lines = engine.dispatch(tokens)
        if lines and lines[0] == "__STOP__":
            break
        for line in lines:
            print(line)
    return 0


def main():
    """Entrypoint binding stdin to the engine loop."""
    sys.exit(run_stream(sys.stdin))


if __name__ == "__main__":
    main()
