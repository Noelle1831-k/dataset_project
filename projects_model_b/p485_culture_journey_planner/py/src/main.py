"""CLI routing table and stdin/stdout loop."""
import sys
from lexer import tokenize
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import parse_filter, render_filter, leaderboard
from metrics import render_report

class JourneyCli:
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(self.registry)
        self.engine = OperationEngine(self.registry, self.journal)

    def route(self, tokens):
        command, args = tokens[0].upper(), tokens[1:]
        if command in ("EXIT", "QUIT"):
            return (True, []), True
        if command == "REGISTER":
            return self.engine.register(args), False
        if command == "UPDATE":
            return self.engine.update(args), False
        if command == "REMOVE":
            return self.engine.remove(args), False
        if command == "ROLLBACK":
            return self.engine.rollback(args), False
        if command == "FILTER":
            options = parse_filter(args)
            if options is None:
                return (False, ["ERR BAD_FILTER"]), False
            return (True, render_filter(self.registry.items(), options)), False
        if command == "LEADERBOARD":
            if len(args) > 1:
                return (False, ["ERR BAD_ARG"]), False
            count = 5 if not args else None
            if args:
                from lexer import parse_int
                count = parse_int(args[0], 1, 50)
            if count is None:
                return (False, ["ERR BAD_ARG"]), False
            return (True, leaderboard(self.registry.items(), count)), False
        if command == "REPORT":
            if args:
                return (False, ["ERR BAD_ARG"]), False
            return (True, render_report(self.registry.items())), False
        if command == "INSPECT":
            if len(args) != 1:
                return (False, ["ERR BAD_ARG"]), False
            site = self.registry.get(args[0])
            if site is None:
                return (False, ["ERR NOT_FOUND"]), False
            from domain import canonical_site
            return (True, [canonical_site(site)]), False
        return (False, ["ERR UNKNOWN"]), False

    def run(self):
        for raw in sys.stdin:
            tokens = tokenize(raw)
            if not tokens:
                continue
            result, stop = self.route(tokens)
            ok, lines = result
            if lines:
                print("\n".join(lines))
            if stop:
                break
        return 0

def main():
    return JourneyCli().run()

if __name__ == "__main__":
    raise SystemExit(main())
