"""stdin-to-stdout command loop for the p218 data profiler."""

import sys

from journal import JournalLog
from lexer import CommandError, decode_id, decode_int, reject_unknown, require, tokenize
from metrics import format_profile
from ops import OperationEngine
from registry import Registry
from search import filter_datasets, rank_datasets


class ProfilerApp:
    """Route protocol commands onto the profiler service modules."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def dispatch(self, command, params):
        """Execute one command and return ordered output lines."""
        if command == "REGISTER":
            return [self.engine.register(params)]
        if command == "UPDATE":
            return [self.engine.update(params)]
        if command == "REMOVE":
            return [self.engine.remove(params)]
        if command == "ROLLBACK":
            return [self.engine.rollback(params)]
        if command == "PROFILE":
            reject_unknown(params, {"id", "band"})
            require(params, ("id",))
            ident = decode_id(params["id"])
            dataset = self.registry.get(ident)
            if dataset is None:
                raise CommandError("NOT_FOUND")
            band = decode_int(params["band"], "band", 0, 1000000000) if "band" in params else 0
            return [format_profile(dataset, band)]
        if command == "RANK":
            return rank_datasets(self.registry, params)
        if command == "FILTER":
            return filter_datasets(self.registry, params)
        raise CommandError("UNKNOWN_CMD")

    def run(self, source):
        """Consume lines until EOF or an explicit exit token."""
        for raw in source:
            try:
                parsed = tokenize(raw)
                if parsed is None:
                    continue
                command, params = parsed
                if command in ("EXIT", "QUIT"):
                    break
                for line in self.dispatch(command, params):
                    print(line)
            except CommandError as error:
                print("ERR " + error.code)
            except Exception:
                print("ERR INTERNAL")
        return 0


def main():
    """Program entry point; always reports a successful process status."""
    return ProfilerApp().run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
