"""Command router and stdin -> stdout loop for the referee simulator."""
import sys

import domain
from journal import JournalLog
from lexer import LexError, decode_choice, decode_int, decode_pairs, decode_team, split_line
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import SearchIndex

INIT_KEYS = ("home", "away", "mode")
STEP_KEYS = ("n",)
FLAG_KEYS = ("team", "kind")
QUERY_KEYS = ("filter", "value")


class CliApp:
    """Routes parsed commands to the engine, journal and metrics services."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)
        self.search = SearchIndex(self.journal)
        self.metrics = MetricsCalculator(self.registry)

    def run(self, raw):
        """Execute one raw line and return (lines, stop) where stop ends the loop."""
        parsed = split_line(raw)
        if parsed is None:
            return [], False
        word, tokens = parsed
        try:
            if word in ("EXIT", "QUIT"):
                return [], True
            if word == "INIT":
                fields = decode_pairs(tokens, INIT_KEYS)
                home = decode_team(fields, "home")
                away = decode_team(fields, "away")
                mode = decode_choice(fields, "mode", domain.MODES)
                return [self.engine.init_match(home, away, mode)], False
            if word == "STEP":
                fields = decode_pairs(tokens, STEP_KEYS)
                return [self.engine.step(decode_int(fields, "n", 1, 50))], False
            if word == "FLAG":
                fields = decode_pairs(tokens, FLAG_KEYS)
                team = decode_team(fields, "team")
                kind = decode_choice(fields, "kind", domain.FLAG_KINDS)
                return [self.engine.flag(team, kind)], False
            if word == "UNDO":
                return [self.engine.undo()], False
            if word == "STATE":
                return [self.engine.state()], False
            if word == "STATS":
                if self.engine.attached() is not True:
                    raise LexError("STATE", "no match")
                return [self.metrics.render(self.registry, self.engine.match, self.journal)], False
            if word == "QUERY":
                return self._query(tokens), False
            raise LexError("SYNTAX", word)
        except LexError as exc:
            return ["ERR %s" % exc.code], False

    def _query(self, tokens):
        """Validate and execute a journal predicate query."""
        fields = decode_pairs(tokens, QUERY_KEYS)
        field = decode_choice(fields, "filter", ("KIND", "TEAM", "MODE"))
        value = fields.get("value")
        if value is None:
            raise LexError("ARG", "value")
        if not self.engine.attached():
            raise LexError("STATE", "no match")
        probe = value.lower() if field == "TEAM" else value.upper()
        if not self.search.matches(field.lower(), probe, self.registry):
            raise LexError("ARG", value)
        hits = self.search.count(field.lower(), probe)
        return [self.metrics.render_query(hits, field.lower(), probe)]


def main():
    """Consume stdin until EOF/EXIT and stream result lines to stdout."""
    app = CliApp()
    for raw in sys.stdin:
        lines, stop = app.run(raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
