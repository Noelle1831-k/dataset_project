"""Predicate filtering and deterministic multi-key leaderboards."""
from domain import GENRES, THEMES
from lexer import (LexError, allowed_arg, int_arg, reject_unknown)
from metrics import calculate, metric_value, render_song


class Searcher:
    """Read-only query facade over the indexed registry."""

    def __init__(self, registry):
        self.registry = registry

    def filter(self, fields):
        reject_unknown(fields, {"genre", "theme", "min_words", "max_words"})
        genre = allowed_arg(fields, "genre", GENRES, False, None)
        theme = allowed_arg(fields, "theme", THEMES, False, None)
        minimum = int_arg(fields, "min_words", 0, 1000, False)
        maximum = int_arg(fields, "max_words", 0, 1000, False)
        if minimum is not None and maximum is not None and minimum > maximum:
            raise LexError("ARG")
        picked = []
        for song in self.registry.ordered():
            words = len(song.words())
            if genre is not None and song.genre != genre:
                continue
            if theme is not None and song.theme != theme:
                continue
            if minimum is not None and words < minimum:
                continue
            if maximum is not None and words > maximum:
                continue
            picked.append(song)
        lines = ["OK FILTER count=%d" % len(picked)]
        for song in picked:
            lines.append(render_song(song))
        return lines

    def leaderboard(self, fields):
        reject_unknown(fields, {"by", "top"})
        by = allowed_arg(fields, "by", ("words", "tone", "rhyme", "repeat", "score"))
        top = int_arg(fields, "top", 1, 20)
        rows = []
        for song in self.registry.ordered():
            stats = calculate(song)
            rows.append((song.sid, metric_value(stats, by)))
        if not rows:
            raise LexError("EMPTY")
        rows.sort(key=lambda row: (-row[1], row[0]))
        rows = rows[:top]
        lines = ["OK LEADERBOARD by=%s count=%d" % (by, len(rows))]
        for index in range(len(rows)):
            lines.append("RANK pos=%d id=%s value=%d" %
                         (index + 1, rows[index][0], rows[index][1]))
        return lines
