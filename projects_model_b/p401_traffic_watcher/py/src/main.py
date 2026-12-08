"""Traffic Watcher stdin-to-stdout command router."""
import sys

from journal import Journal
from lexer import LexError, ensure_keys, parse_id, parse_line
from metrics import aggregate_line, report_entity_line
from ops import OperationEngine
from registry import Registry
from search import filter_segments, leaderboard
import search


REPORT_KEYS = {"id"}


class TrafficWatcher:
    """Owns the single state graph for one CLI session."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.engine = OperationEngine(self.registry, self.journal)

    def dispatch(self, verb, params):
        if verb == "REGISTER":
            return self.engine.register(params)
        if verb == "UPDATE":
            return self.engine.update(params)
        if verb == "REMOVE":
            return self.engine.remove(params)
        if verb == "ROLLBACK":
            return self.engine.rollback(params)
        if verb == "FILTER":
            return filter_segments(self.registry, params)
        if verb == "LEADERBOARD":
            return leaderboard(self.registry, params)
        if verb == "REPORT":
            return self.report(params)
        if verb == "EXIT":
            ensure_keys(params, set())
            return {"ok": True, "lines": [], "stop": True}
        raise LexError("SYNTAX")

    def report(self, params):
        ensure_keys(params, REPORT_KEYS)
        if "id" in params:
            segment = self.registry.get(parse_id(params))
            if segment is None:
                raise LexError("NOT_FOUND")
            return {"ok": True, "lines": [report_entity_line(segment)]}
        segments = self.registry.all_segments()
        top_id = "-"
        if segments:
            top_id = search.ordered_segments(segments)[0].id
        line = aggregate_line(segments, self.registry.status_counts(), top_id)
        return {"ok": True, "lines": [line]}


def run_stream(stream):
    watcher = TrafficWatcher()
    for raw_line in stream:
        try:
            parsed = parse_line(raw_line)
            if parsed is None:
                continue
            verb, params = parsed
            result = watcher.dispatch(verb, params)
            for line in result.get("lines", []):
                print(line)
            if result.get("stop"):
                break
        except LexError as exc:
            print("ERR " + exc.code)
        except Exception:
            print("ERR SYNTAX")


def main():
    run_stream(sys.stdin)


if __name__ == "__main__":
    main()
