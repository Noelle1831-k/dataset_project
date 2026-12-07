"""Stateful domain operations and policy validation."""
from domain import build_snippet, revised_snippet, valid_id
from lexer import LexError, ensure_keys, parse_choice, parse_int, parse_metrics
from registry import Repository
from journal import JournalLog
from search import build_filter, build_leaderboard, filter_items, ranked_items
from metrics import render_filter, render_leaderboard, render_report


class OperationEngine:
    """Coordinates registry, journal, search and metrics."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def _register(self, pairs):
        ensure_keys(pairs, ("id", "lang", "loc", "cyclo", "depth", "dup"),
                    ("id", "lang", "loc", "cyclo", "depth", "dup"))
        ident = pairs["id"]
        if not valid_id(ident):
            raise LexError("ARG")
        lang = parse_choice(pairs["lang"], ("c", "cpp", "js", "py"), "lang")
        values = parse_metrics(pairs)
        if values["dup"] > values["loc"]:
            raise LexError("ARG")
        if self.repository.contains(ident):
            return False, ["ERR DUP_ID"]
        snippet = build_snippet(ident, lang, values,
                                self.repository.next_seq())
        self.repository.put(snippet)
        self.journal.record("register", ident, None)
        return True, [f"OK REGISTER id={ident} risk={snippet.risk} "
                      f"grade={snippet.grade}"]

    def _update(self, pairs):
        ensure_keys(pairs, ("id", "loc", "cyclo", "depth", "dup"), ("id",))
        ident = pairs["id"]
        if not valid_id(ident):
            raise LexError("ARG")
        current = self.repository.get(ident)
        if current is None:
            return False, ["ERR NOT_FOUND"]
        changes = parse_metrics(pairs, need_any=True)
        merged_dup = changes.get("dup", current.dup)
        merged_loc = changes.get("loc", current.loc)
        if merged_dup > merged_loc:
            raise LexError("ARG")
        before = current.snapshot()
        snippet = revised_snippet(current, changes)
        self.repository.put(snippet)
        self.journal.record("update", ident, before)
        return True, [f"OK UPDATE id={ident} risk={snippet.risk} "
                      f"grade={snippet.grade}"]

    def _remove(self, pairs):
        ensure_keys(pairs, ("id",), ("id",))
        ident = pairs["id"]
        if not valid_id(ident):
            raise LexError("ARG")
        current = self.repository.get(ident)
        if current is None:
            return False, ["ERR NOT_FOUND"]
        before = current.snapshot()
        self.repository.remove(ident)
        self.journal.record("remove", ident, before)
        return True, [f"OK REMOVE id={ident}"]

    def _rollback(self, pairs):
        ensure_keys(pairs, ("steps",))
        steps = parse_int(pairs.get("steps", "1"), 1, 1000, "steps")
        if self.journal.depth() == 0:
            return False, ["ERR EMPTY"]
        reverted = self.journal.rollback(self.repository, steps)
        return True, [f"OK ROLLBACK reverted={reverted} "
                      f"remaining={self.journal.depth()}"]

    def _filter(self, pairs):
        criteria = build_filter(pairs)
        chosen = filter_items(self.repository.all_items(), criteria)
        return True, render_filter(chosen)

    def _leaderboard(self, pairs):
        metric, top, order = build_leaderboard(pairs)
        chosen = ranked_items(self.repository.all_items(), metric, order, top)
        return True, render_leaderboard(chosen, metric, top, order)

    def _report(self, pairs):
        ensure_keys(pairs, ())
        return True, render_report(self.repository.all_items())

    def execute(self, command, pairs):
        """Dispatch a validated domain command into ``(ok, lines)``."""
        handlers = {"REGISTER": self._register, "UPDATE": self._update,
                    "REMOVE": self._remove, "ROLLBACK": self._rollback,
                    "FILTER": self._filter, "LEADERBOARD": self._leaderboard,
                    "REPORT": self._report}
        handler = handlers.get(command)
        if handler is None:
            return False, ["ERR CMD"]
        return handler(pairs)
