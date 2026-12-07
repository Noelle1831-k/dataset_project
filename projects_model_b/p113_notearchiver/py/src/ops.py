"""Stateful domain operations, policy guards and error mapping."""

from domain import ACTIVE, ARCHIVED, build, clone
from lexer import MAX_WORDS, decode_ident, decode_int, decode_tags

MUTATION_LIMIT = 1000


class OperationEngine:
    """Applies validated requests to the registry and journals every mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _known(self, req, allowed):
        for key in req.keys:
            if key not in allowed:
                return False
        return True

    def register(self, req):
        if not self._known(req, ("id", "book", "title", "words", "tags")):
            return ["ERR KEY"]
        nid = decode_ident(req.pairs.get("id"))
        book = decode_ident(req.pairs.get("book"))
        title = decode_ident(req.pairs.get("title"))
        words = decode_int(req.pairs.get("words"), 0, MAX_WORDS)
        if nid is None or book is None or title is None or words is None:
            return ["ERR ARG"]
        tags = []
        if "tags" in req.pairs:
            tags = decode_tags(req.pairs["tags"])
            if tags is None:
                return ["ERR ARG"]
        if self.registry.has(nid):
            return ["ERR DUP"]
        note = build(nid, book, title, words, tags)
        self.registry.add(note)
        self.journal.record(None, note)
        return ["OK REGISTER id=%s rev=%d" % (nid, note.rev)]

    def update(self, req):
        if not self._known(req, ("id", "book", "title", "words", "tags", "tag")):
            return ["ERR KEY"]
        nid = decode_ident(req.pairs.get("id"))
        if nid is None:
            return ["ERR ARG"]
        note = self.registry.get(nid)
        if note is None:
            return ["ERR NOT_FOUND"]
        fields = [key for key in req.keys if key != "id"]
        if not fields:
            return ["ERR ARG"]
        book = note.book
        if "book" in req.pairs:
            book = decode_ident(req.pairs["book"])
        title = note.title
        if "title" in req.pairs:
            title = decode_ident(req.pairs["title"])
        words = note.words
        if "words" in req.pairs:
            words = decode_int(req.pairs["words"], 0, MAX_WORDS)
        tags = list(note.tags)
        if "tags" in req.pairs:
            tags = decode_tags(req.pairs["tags"])
        if "tag" in req.pairs:
            extra = decode_tags(req.pairs["tag"])
            if extra is None:
                return ["ERR ARG"]
            for item in extra:
                if item not in tags:
                    tags.append(item)
        if book is None or title is None or words is None or tags is None:
            return ["ERR ARG"]
        if len(tags) > 8:
            return ["ERR ARG"]
        before = clone(note)
        note.book = book
        note.title = title
        note.words = words
        note.tags = tags
        note.rev += 1
        self.journal.record(before, note)
        return ["OK UPDATE id=%s rev=%d" % (nid, note.rev)]

    def _transition(self, req, target, verb):
        if not self._known(req, ("id",)):
            return ["ERR KEY"]
        nid = decode_ident(req.pairs.get("id"))
        if nid is None:
            return ["ERR ARG"]
        note = self.registry.get(nid)
        if note is None:
            return ["ERR NOT_FOUND"]
        if note.status == target:
            return ["ERR STATE"]
        before = clone(note)
        note.status = target
        note.rev += 1
        self.journal.record(before, note)
        return ["OK %s id=%s status=%s rev=%d" % (verb, nid, target, note.rev)]

    def archive(self, req):
        return self._transition(req, ARCHIVED, "ARCHIVE")

    def restore(self, req):
        return self._transition(req, ACTIVE, "RESTORE")

    def rollback(self, req):
        if not self._known(req, ("n",)):
            return ["ERR KEY"]
        count = decode_int(req.pairs.get("n"), 1, MUTATION_LIMIT)
        if count is None:
            return ["ERR ARG"]
        undone = self.journal.undo(count, self.registry)
        if undone == 0:
            return ["ERR EMPTY"]
        return ["OK ROLLBACK undone=%d live=%d" % (undone, self.registry.size())]
