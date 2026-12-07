"""Stateful command policies for phrasebook mutations and queries."""
from domain import Phrase, clone_book, find_phrase, make_book
from lexer import CATEGORIES, GOALS, is_word, parse_int, require_fields
from registry import MAX_BOOKS, MAX_PHRASES
from search import build_leaderboard


def _pick(fields, key, low, high, default=None):
    if key not in fields:
        return default, None
    value = parse_int(fields[key])
    if value is None or value < low or value > high:
        return None, "ARG"
    return value, None


def _fail(code):
    return ["ERR " + code], False


class OperationEngine:
    """Executes validated domain commands against registry and journal."""
    def execute(self, command, fields, registry, journal):
        handler = getattr(self, "_" + command.lower(), None)
        if handler is None:
            return _fail("SYNTAX")
        return handler(fields, registry, journal)

    def _register(self, fields, registry, journal):
        if require_fields(fields, {"id", "level", "goal"},
                          {"id", "level", "goal"}) is not None:
            return _fail("ARG")
        book_id = fields["id"]
        if not is_word(book_id, 10):
            return _fail("ARG")
        level, err = _pick(fields, "level", 1, 5)
        if err is not None:
            return _fail(err)
        if fields["goal"] not in GOALS:
            return _fail("ARG")
        if registry.get(book_id) is not None:
            return _fail("EXISTS")
        if registry.count() >= MAX_BOOKS:
            return _fail("LIMIT")
        book = make_book(book_id, level, fields["goal"])
        registry.add(book)
        journal.record("REGISTER", None, book_id)
        return ["OK REGISTER %s level=%d goal=%s" % (book_id, level,
                                                     fields["goal"])], False

    def _add(self, fields, registry, journal):
        if require_fields(fields, {"id", "text", "cat", "level"},
                          {"id", "text", "cat"}) is not None:
            return _fail("ARG")
        book = registry.get(fields["id"])
        if book is None:
            return _fail("NOT_FOUND")
        if not is_word(fields["text"]) or fields["cat"] not in CATEGORIES:
            return _fail("ARG")
        level, err = _pick(fields, "level", 1, 5, 1)
        if err is not None:
            return _fail(err)
        if len(book.phrases) >= MAX_PHRASES:
            return _fail("LIMIT")
        before = clone_book(book)
        pid = book.next_pid
        book.next_pid += 1
        book.phrases.append(Phrase(pid, fields["text"], fields["cat"], level))
        journal.record("ADD", before, book.book_id)
        return ["OK ADD %s pid=%d cat=%s level=%d" % (
            book.book_id, pid, fields["cat"], level)], False

    def _update(self, fields, registry, journal):
        if require_fields(fields, {"id", "level", "goal"}, {"id"}) is not None:
            return _fail("ARG")
        if len(fields) == 1:
            return _fail("ARG")
        book = registry.get(fields["id"])
        if book is None:
            return _fail("NOT_FOUND")
        level, err = _pick(fields, "level", 1, 5, book.level)
        if err is not None:
            return _fail(err)
        goal = fields.get("goal", book.goal)
        if goal not in GOALS:
            return _fail("ARG")
        before = clone_book(book)
        book.level, book.goal = level, goal
        journal.record("UPDATE", before, book.book_id)
        return ["OK UPDATE %s level=%d goal=%s" % (book.book_id, level, goal)], False

    def _remove(self, fields, registry, journal):
        if require_fields(fields, {"id", "pid"}, {"id"}) is not None:
            return _fail("ARG")
        book = registry.get(fields["id"])
        if book is None:
            return _fail("NOT_FOUND")
        pid, err = _pick(fields, "pid", 1, 1000000)
        if err is not None:
            return _fail(err)
        before = clone_book(book)
        if pid is None:
            registry.remove(book.book_id)
            journal.record("REMOVE_BOOK", before, book.book_id)
            return ["OK REMOVE book=%s" % before.book_id], False
        phrase = find_phrase(book, pid)
        if phrase is None:
            return _fail("NOT_FOUND")
        book.phrases.remove(phrase)
        journal.record("REMOVE_PHRASE", before, book.book_id)
        return ["OK REMOVE %s pid=%d" % (book.book_id, pid)], False

    def _quiz(self, fields, registry, journal):
        if require_fields(fields, {"id", "pid", "ok"},
                          {"id", "pid", "ok"}) is not None:
            return _fail("ARG")
        book = registry.get(fields["id"])
        if book is None:
            return _fail("NOT_FOUND")
        pid, err = _pick(fields, "pid", 1, 1000000)
        if err is not None:
            return _fail(err)
        ok, err = _pick(fields, "ok", 0, 1)
        if err is not None:
            return _fail(err)
        phrase = find_phrase(book, pid)
        if phrase is None:
            return _fail("NOT_FOUND")
        before = clone_book(book)
        phrase.attempts += 1
        phrase.correct += ok
        journal.record("QUIZ", before, book.book_id)
        return ["OK QUIZ %s pid=%d attempts=%d correct=%d" % (
            book.book_id, pid, phrase.attempts, phrase.correct)], False

    def _leaderboard(self, fields, registry, journal):
        if require_fields(fields, {"top", "category", "level"}, set()) is not None:
            return _fail("ARG")
        top, err = _pick(fields, "top", 1, 50, 5)
        if err is not None:
            return _fail(err)
        category = fields.get("category")
        if category is not None and category not in CATEGORIES:
            return _fail("ARG")
        level, err = _pick(fields, "level", 1, 5)
        if err is not None:
            return _fail(err)
        return build_leaderboard(registry, top, category, level), False

    def _rollback(self, fields, registry, journal):
        if require_fields(fields, {"n"}, {"n"}) is not None:
            return _fail("ARG")
        count, err = _pick(fields, "n", 1, 100)
        if err is not None:
            return _fail(err)
        if journal.size() == 0:
            return _fail("EMPTY")
        if count > journal.size():
            return _fail("ARG")
        restored = journal.rollback(registry, count)
        return ["OK ROLLBACK restored=%d depth=%d" % (
            restored, journal.size())], False
