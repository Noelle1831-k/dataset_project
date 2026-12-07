"""Command router and stdin -> stdout loop for Mystic Maze."""

import sys

from journal import JournalLog
from lexer import VERBS, CommandError, parse_uint, reject_extra, require_keys, tokenize
from metrics import render_hero, render_rank, render_summary, summarize
from ops import OperationEngine
from registry import Registry
from search import filter_heroes, top_k


class MazeCli:
    """Table-dispatched command interpreter over one maze session."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def execute(self, line):
        verb, params = tokenize(line)
        if verb not in VERBS:
            raise CommandError("SYNTAX")
        if verb in ("EXIT", "QUIT"):
            if params:
                raise CommandError("SYNTAX")
            return [], True
        if verb == "REGISTER":
            return self.engine.register(params), False
        if verb == "MOVE":
            return self.engine.move(params), False
        if verb == "ENGAGE":
            return self.engine.engage(params), False
        if verb == "UPGRADE":
            return self.engine.upgrade(params), False
        if verb == "FILTER":
            return self._filter(params), False
        if verb == "SCORE":
            return self._score(params), False
        if verb == "ROLLBACK":
            return self._rollback(params), False
        raise CommandError("SYNTAX")

    def _filter(self, params):
        require_keys(params, ("kind", "min_score"))
        reject_extra(params, ("kind", "min_score"))
        kind = params["kind"].lower()
        if kind not in ("active", "fallen", "all"):
            raise CommandError("BAD_ARG")
        min_score = parse_uint(params["min_score"], 0, 100000)
        chosen = filter_heroes(self.registry.heroes(), kind, min_score)
        lines = [render_summary(summarize(chosen))]
        for hero in chosen:
            lines.append(render_hero(hero))
        return lines

    def _score(self, params):
        require_keys(params, ("top",))
        reject_extra(params, ("top",))
        top = parse_uint(params["top"], 1, 10)
        chosen = top_k(self.registry.heroes(), top)
        lines = [f"LEADERBOARD count={len(chosen)} top={top}"]
        for index, hero in enumerate(chosen, 1):
            lines.append(render_rank(index, hero))
        return lines

    def _rollback(self, params):
        require_keys(params, ("steps",))
        reject_extra(params, ("steps",))
        steps = parse_uint(params["steps"], 1, 20)
        restored = self.journal.rewind(steps)
        if restored is None:
            raise CommandError("NO_HISTORY")
        self.registry.restore(restored)
        return [f"OK ROLLBACK steps={steps} heroes={self.registry.count()}"]

    def run(self, stream):
        for raw in stream:
            line = raw.strip()
            if not line:
                continue
            try:
                lines, stop = self.execute(line)
            except CommandError as err:
                sys.stdout.write(f"ERR {err.code}\n")
                continue
            for text in lines:
                sys.stdout.write(text + "\n")
            if stop:
                break


def main():
    """Entry point: interpret stdin until EXIT/QUIT/EOF."""
    MazeCli().run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
