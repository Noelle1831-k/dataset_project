"""Command table, report branches, and stdin-to-stdout engine loop."""
import sys

from lexer import LexError, allowed_keys, decode_uint, tokenize
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from domain import BUILD_SPECS, valid_type
from metrics import render_filter, render_rank, render_state, render_stats

class CommandRouter:
    """Validates per-command key sets and dispatches work."""
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def report(self, tokens):
        mode = tokens.get("mode", "")
        if mode == "state" and allowed_keys(tokens, {"mode"}):
            return [render_state(self.registry)]
        if mode == "stats" and allowed_keys(tokens, {"mode"}):
            return [render_stats(self.registry)]
        if mode == "rank" and allowed_keys(tokens, {"mode", "top"}):
            if not self.registry.active:
                return ["ERR STATE"]
            top = decode_uint(tokens, "top", 1, 10, 3)
            return render_rank(self.registry, top)
        if mode == "filter" and allowed_keys(tokens, {"mode", "type", "min_level"}):
            if not self.registry.active:
                return ["ERR STATE"]
            kind = tokens.get("type", None)
            if kind is not None and not valid_type(kind):
                return ["ERR ARG"]
            minimum = decode_uint(tokens, "min_level", 1, 3, 1)
            return render_filter(self.registry, kind, minimum)
        return ["ERR ARG"]

    def dispatch(self, command, tokens):
        if command in ("EXIT", "QUIT"):
            return [], True
        if command == "INIT":
            return [self.engine.init(tokens)], False
        if command == "BUILD":
            if not allowed_keys(tokens, {"id", "type"}):
                return ["ERR ARG"], False
            return [self.engine.build(tokens)], False
        if command == "RECRUIT":
            if not allowed_keys(tokens, {"n"}):
                return ["ERR ARG"], False
            return [self.engine.recruit(tokens)], False
        if command == "RAID":
            if not allowed_keys(tokens, {"target", "units"}):
                return ["ERR ARG"], False
            return [self.engine.raid(tokens)], False
        if command == "STEP":
            if not allowed_keys(tokens, {"turns"}):
                return ["ERR ARG"], False
            return [self.engine.step(tokens)], False
        if command == "ROLLBACK":
            if not allowed_keys(tokens, {"n"}):
                return ["ERR ARG"], False
            return [self.engine.rollback(tokens)], False
        if command == "REPORT":
            return self.report(tokens), False
        return ["ERR UNKNOWN"], False

def run(lines):
    router = CommandRouter()
    output = []
    for raw in lines:
        command, tokens, error = tokenize(raw)
        if error is None and command == "":
            continue
        if error is not None:
            output.append("ERR %s" % error)
            continue
        try:
            messages, stop = router.dispatch(command, tokens)
        except (LexError, ValueError, TypeError):
            messages, stop = ["ERR ARG"], False
        output.extend(messages)
        if stop:
            break
    return output

def main():
    lines = sys.stdin.read().splitlines()
    for line in run(lines):
        print(line)

if __name__ == "__main__":
    main()
