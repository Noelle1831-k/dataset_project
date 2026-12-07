"""Stateful song operations, validation policy and journal wiring."""

import domain as dom
import lexer
import metrics


class OperationEngine:
    """Applies mutating lyric commands against a registry + journal pair."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _record(self, tag):
        self.journal.record(self.registry, tag)

    def register(self, rest):
        try:
            pairs = lexer.split_pairs(rest)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        for key in ("id", "title", "genre", "bpm"):
            if key not in pairs:
                return ["ERR MISSING_ARG"]
        sid = pairs["id"]
        title = pairs["title"]
        genre = pairs["genre"].lower()
        if not dom.is_valid_id(sid):
            return ["ERR BAD_ID"]
        if not dom.is_valid_title(title):
            return ["ERR BAD_TITLE"]
        if not dom.is_valid_genre(genre):
            return ["ERR BAD_GENRE"]
        try:
            bpm = lexer.parse_int(pairs["bpm"])
        except ValueError:
            return ["ERR BAD_BPM"]
        if not dom.is_valid_bpm(bpm):
            return ["ERR BAD_BPM"]
        if self.registry.get(sid) is not None:
            return ["ERR DUP_ID"]
        self._record("REGISTER " + sid)
        self.registry.add(dom.Song(sid, title, genre, bpm))
        return ["OK REGISTERED " + sid]

    def add_line(self, rest):
        try:
            key, sid, remainder = lexer.take_pair(rest)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        if key != "id":
            return ["ERR BAD_ARG"]
        if not remainder.startswith("text="):
            return ["ERR MISSING_ARG"]
        tokens, letters = lexer.tokenize_words(remainder[5:])
        if not tokens:
            return ["ERR BAD_TEXT"]
        song = self.registry.get(sid)
        if song is None:
            return ["ERR NOT_FOUND"]
        self._record("LINE " + sid)
        dom.append_line(song, tokens, letters)
        return ["OK LINE %s lines=%d words=%d" % (sid, song.lines, song.words)]

    def update(self, rest):
        try:
            pairs = lexer.split_pairs(rest)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        for key in ("id", "field", "value"):
            if key not in pairs:
                return ["ERR MISSING_ARG"]
        sid = pairs["id"]
        field = pairs["field"].lower()
        value = pairs["value"]
        if field not in dom.UPDATE_FIELDS:
            return ["ERR BAD_FIELD"]
        if field == "title" and not dom.is_valid_title(value):
            return ["ERR BAD_TITLE"]
        if field == "genre" and not dom.is_valid_genre(value.lower()):
            return ["ERR BAD_GENRE"]
        status = ""
        if field == "status":
            status = value.upper()
            if not dom.is_valid_status(status):
                return ["ERR BAD_STATUS"]
        if field == "bpm":
            try:
                number = lexer.parse_int(value)
            except ValueError:
                return ["ERR BAD_BPM"]
            if not dom.is_valid_bpm(number):
                return ["ERR BAD_BPM"]
        song = self.registry.get(sid)
        if song is None:
            return ["ERR NOT_FOUND"]
        self._record("UPDATE " + sid)
        if field == "title":
            song.title = value
        elif field == "genre":
            song.genre = value.lower()
        elif field == "status":
            song.status = status
        else:
            song.bpm = number
        return ["OK UPDATED %s %s=%s" % (sid, field, getattr(song, field))]

    def remove(self, rest):
        try:
            pairs = lexer.split_pairs(rest)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        if "id" not in pairs:
            return ["ERR MISSING_ARG"]
        sid = pairs["id"]
        if self.registry.get(sid) is None:
            return ["ERR NOT_FOUND"]
        self._record("REMOVE " + sid)
        self.registry.remove(sid)
        return ["OK REMOVED " + sid]

    def report(self, rest):
        try:
            pairs = lexer.split_pairs(rest)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        if "id" not in pairs:
            return ["ERR MISSING_ARG"]
        song = self.registry.get(pairs["id"])
        if song is None:
            return ["ERR NOT_FOUND"]
        return [metrics.render_report(song)]

    def rollback(self, rest):
        try:
            pairs = lexer.split_pairs(rest)
            steps = lexer.parse_int(pairs["steps"])
        except (ValueError, KeyError) as exc:
            code = str(exc) if isinstance(exc, ValueError) else "MISSING_ARG"
            return ["ERR " + code]
        if steps < 0:
            return ["ERR BAD_ARG"]
        if steps > 0:
            state = self.journal.rollback(steps)
            if state is None:
                return ["ERR ROLLBACK_RANGE"]
            self.registry.restore(state)
        return ["OK ROLLBACK steps=%d songs=%d journal=%d" % (
            steps, self.registry.count(), self.journal.depth())]
