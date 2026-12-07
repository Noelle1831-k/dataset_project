"""Indexed session repository with lookup helpers and aggregate counters."""
from domain import DomainError


class Registry:
    """Insertion-ordered repository keyed by session id."""

    def __init__(self):
        self._items = {}
        self._order = []
        self._lang_count = {}

    def add(self, session):
        """Insert a new session, rejecting duplicate ids."""
        if session.sid in self._items:
            raise DomainError("DUP_ID")
        self._items[session.sid] = session
        self._order.append(session.sid)
        self._lang_count[session.lang] = self._lang_count.get(session.lang, 0) + 1
        return session

    def restore(self, session):
        """Reinsert a journaled snapshot during rollback."""
        if session.sid in self._items:
            self.replace(session)
            return session
        self._items[session.sid] = session
        self._order.append(session.sid)
        self._lang_count[session.lang] = self._lang_count.get(session.lang, 0) + 1
        return session

    def replace(self, session):
        """Overwrite an existing entity without disturbing ordering."""
        self._items[session.sid] = session
        return session

    def get(self, sid):
        """Lookup that returns None for unknown ids."""
        return self._items.get(sid)

    def require(self, sid):
        """Lookup that raises NO_ENTITY for unknown ids."""
        item = self._items.get(sid)
        if item is None:
            raise DomainError("NO_ENTITY")
        return item

    def remove(self, sid):
        """Delete a session and maintain the language counters."""
        item = self.require(sid)
        del self._items[sid]
        if sid in self._order:
            self._order.remove(sid)
        remaining = self._lang_count.get(item.lang, 0) - 1
        if remaining <= 0:
            self._lang_count.pop(item.lang, None)
        else:
            self._lang_count[item.lang] = remaining
        return item

    def ids(self):
        """Registration-ordered id list."""
        return list(self._order)

    def all(self):
        """Registration-ordered entity list."""
        return [self._items[sid] for sid in self._order if sid in self._items]

    def count(self):
        return len(self._items)

    def by_lang(self, lang):
        """Sessions filtered by language, preserving registration order."""
        return [item for item in self.all() if item.lang == lang]

    def lang_count(self, lang):
        return self._lang_count.get(lang, 0)
