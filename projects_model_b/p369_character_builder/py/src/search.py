"""Predicate filtering, deterministic multi-key ordering and top-K reports."""

from lexer import LexError, decode_enum, decode_int
import metrics


class SearchQuery:
    """Parsed report predicate with stable ascending-id tie breaking."""

    def __init__(self, args):
        self.race = self._enum(args, "race", ("HUMAN", "ELF", "DWARF", "ORC"))
        self.klass = self._enum(args, "class", ("WARRIOR", "MAGE", "ROGUE", "CLERIC"))
        self.min_level = self._int(args, "min_level", 0, 99)
        self.max_level = self._int(args, "max_level", 0, 99)
        self.sort = self._enum(args, "sort", ("SCORE", "NAME", "LEVEL", "XP", "POINTS")) or "SCORE"
        self.order = self._enum(args, "order", ("ASC", "DESC")) or "DESC"
        self.top = self._int(args, "top", 1, 1000)
        allowed = {"race", "class", "min_level", "max_level", "sort", "order", "top"}
        if set(args) - allowed:
            raise LexError("BAD_ARG")

    @staticmethod
    def _enum(args, key, choices):
        if key not in args:
            return None
        try:
            return decode_enum(args[key], choices)
        except LexError as exc:
            raise LexError("BAD_ARG") from exc

    @staticmethod
    def _int(args, key, low, high):
        if key not in args:
            return None
        try:
            return decode_int(args[key], low, high)
        except LexError as exc:
            raise LexError("BAD_ARG") from exc

    def matches(self, character):
        """Evaluate all supplied predicates with short-circuit guards."""
        if self.race is not None and character.race != self.race:
            return False
        if self.klass is not None and character.klass != self.klass:
            return False
        if self.min_level is not None and character.level < self.min_level:
            return False
        if self.max_level is not None and character.level > self.max_level:
            return False
        return True

    def select(self, characters):
        """Filter, order and cap rows while preserving ascending-id ties."""
        rows = [item for item in characters if self.matches(item)]
        rows.sort(key=lambda item: item.ident)
        reverse = self.order == "DESC"
        if self.sort == "SCORE":
            rows.sort(key=lambda item: item.score(), reverse=reverse)
        elif self.sort == "NAME":
            rows.sort(key=lambda item: item.name, reverse=reverse)
        elif self.sort == "LEVEL":
            rows.sort(key=lambda item: item.level, reverse=reverse)
        elif self.sort == "XP":
            rows.sort(key=lambda item: item.xp, reverse=reverse)
        else:
            rows.sort(key=lambda item: item.points, reverse=reverse)
        if self.top is not None:
            return rows[:self.top]
        return rows


def render_report(characters, args):
    """Build summary and ranked output lines from a validated query."""
    query = SearchQuery(args)
    rows = query.select(characters)
    scores = [row.score() for row in rows]
    summary = metrics.summary_line(scores)
    lines = [f"OK REPORT count={len(rows)} {summary}"]
    for index, row in enumerate(rows, start=1):
        lines.append(metrics.rank_line(index, row))
    return lines
