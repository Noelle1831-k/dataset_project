"""Stateful snippet operations, argument policy and threshold gating."""

import lexer
import domain
import registry
import journal
import search
import metrics

REGISTER_KEYS = ("id", "lang", "tags", "score", "size")
UPDATE_KEYS = ("id", "score", "tags")
FILTER_KEYS = ("lang", "tag", "min", "max", "sort", "order", "limit")
DEFAULT_LIMIT = 10
LIMIT_MAX = 50
ROLLBACK_MAX = 4096
VERBS = ("REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT")


def ok(lines):
    return (True, lines)


def fail(code):
    return (False, code)


class OperationEngine:
    """Owns the registry and journal; every mutation goes through here."""

    def __init__(self):
        self.store = registry.Registry()
        self.log = journal.JournalLog()

    def dispatch(self, verb, fields):
        """Route a parsed frame to the matching handler."""
        if verb == "REGISTER":
            return self.do_register(fields)
        if verb == "UPDATE":
            return self.do_update(fields)
        if verb == "REMOVE":
            return self.do_remove(fields)
        if verb == "ROLLBACK":
            return self.do_rollback(fields)
        if verb == "FILTER":
            return self.do_filter(fields)
        if verb == "LEADERBOARD":
            return self.do_leaderboard(fields)
        if verb == "REPORT":
            return self.do_report(fields)
        return (False, "UNKNOWN")

    def do_register(self, fields):
        if not lexer.check_keys(fields, REGISTER_KEYS, REGISTER_KEYS):
            return fail("SYNTAX")
        sid = fields["id"]
        if not domain.is_id(sid):
            return fail("ARG")
        lang = fields["lang"]
        if not domain.is_lang(lang):
            return fail("ARG")
        tags = domain.canonical_tags(fields["tags"])
        if tags is None:
            return fail("ARG")
        score = lexer.decode_int(fields["score"], domain.SCORE_MIN, domain.SCORE_MAX)
        size = lexer.decode_int(fields["size"], domain.SIZE_MIN, domain.SIZE_MAX)
        if score is None or size is None:
            return fail("ARG")
        if self.store.has(sid):
            return fail("EXISTS")
        snippet = domain.Snippet(sid, lang, tags, score, size, 1)
        self.store.put(snippet)
        self.log.record("reg", sid, None)
        return ok(["OK REGISTER id=%s v=1 total=%d" % (sid, self.store.count())])

    def do_update(self, fields):
        if not lexer.check_keys(fields, UPDATE_KEYS, ("id",)):
            return fail("SYNTAX")
        if "score" not in fields and "tags" not in fields:
            return fail("SYNTAX")
        sid = fields["id"]
        if not domain.is_id(sid):
            return fail("ARG")
        snippet = self.store.get(sid)
        if snippet is None:
            return fail("NOT_FOUND")
        score = snippet.score
        tags = list(snippet.tags)
        if "score" in fields:
            score = lexer.decode_int(fields["score"], domain.SCORE_MIN, domain.SCORE_MAX)
            if score is None:
                return fail("ARG")
        if "tags" in fields:
            tags = domain.canonical_tags(fields["tags"])
            if tags is None:
                return fail("ARG")
        self.log.record("upd", sid, snippet.snapshot())
        self.store.put(domain.Snippet(sid, snippet.lang, tags, score, snippet.size, snippet.version + 1))
        return ok(["OK UPDATE id=%s v=%d score=%d tags=%s" % (sid, snippet.version + 1, score, domain.join_tags(tags))])

    def do_remove(self, fields):
        if not lexer.check_keys(fields, ("id",), ("id",)):
            return fail("SYNTAX")
        sid = fields["id"]
        if not domain.is_id(sid):
            return fail("ARG")
        snippet = self.store.get(sid)
        if snippet is None:
            return fail("NOT_FOUND")
        self.log.record("rm", sid, snippet.snapshot())
        self.store.delete(sid)
        return ok(["OK REMOVE id=%s total=%d" % (sid, self.store.count())])

    def do_rollback(self, fields):
        if not lexer.check_keys(fields, ("n",), ("n",)):
            return fail("SYNTAX")
        steps = lexer.decode_int(fields["n"], 1, ROLLBACK_MAX)
        if steps is None:
            return fail("ARG")
        if self.log.is_empty():
            return fail("EMPTY")
        if steps > self.log.depth():
            return fail("RANGE")
        applied = 0
        for _step in range(steps):
            entry = self.log.pop_last()
            if entry is None:
                break
            kind, sid, snapshot = entry
            if kind == "reg":
                self.store.delete(sid)
            else:
                self.store.put(domain.restore(snapshot))
            applied += 1
        return ok(["OK ROLLBACK applied=%d total=%d" % (applied, self.store.count())])

    def do_filter(self, fields):
        if not lexer.check_keys(fields, FILTER_KEYS, ()):
            return fail("SYNTAX")
        sort_key = fields.get("sort", "score")
        if not domain.is_sort(sort_key):
            return fail("ARG")
        order = fields.get("order", "desc")
        if not domain.is_order(order):
            return fail("ARG")
        limit = lexer.decode_int(fields.get("limit", str(DEFAULT_LIMIT)), 0, LIMIT_MAX)
        if limit is None:
            return fail("ARG")
        lang = fields.get("lang")
        if lang is not None and not domain.is_lang(lang):
            return fail("ARG")
        tag = fields.get("tag")
        if tag is not None and not domain.is_tag(tag):
            return fail("ARG")
        low = domain.SCORE_MIN
        if "min" in fields:
            low = lexer.decode_int(fields["min"], domain.SCORE_MIN, domain.SCORE_MAX)
            if low is None:
                return fail("ARG")
        high = domain.SCORE_MAX
        if "max" in fields:
            high = lexer.decode_int(fields["max"], domain.SCORE_MIN, domain.SCORE_MAX)
            if high is None:
                return fail("ARG")
        if low > high:
            return fail("ARG")
        query = search.Query(lang, tag, low, high, sort_key, order, limit)
        return ok(search.render_filter(self.store.records(), query))

    def do_leaderboard(self, fields):
        if not lexer.check_keys(fields, ("k",), ("k",)):
            return fail("SYNTAX")
        top = lexer.decode_int(fields["k"], 1, 20)
        if top is None:
            return fail("ARG")
        return ok(search.render_leaderboard(self.store.records(), top))

    def do_report(self, fields):
        if not lexer.check_keys(fields, (), ()):
            return fail("SYNTAX")
        return ok(metrics.render_report(self.store))

    def replay_depth(self):
        """Exposed for operators inspecting the pending undo budget."""
        return self.log.depth()
