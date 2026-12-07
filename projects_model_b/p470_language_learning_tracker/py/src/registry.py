"""Indexed learner repository and aggregate counters."""
from domain import Learner


class Repository:
    """In-memory learner table with explicit aggregate helpers."""

    def __init__(self):
        self._rows = {}

    def add(self, learner):
        """Insert a learner, returning False when the ID exists."""
        if learner.learner_id in self._rows:
            return False
        self._rows[learner.learner_id] = learner
        return True

    def get(self, learner_id):
        """Look up a learner by ID."""
        return self._rows.get(learner_id)

    def contains(self, learner_id):
        """Check ID presence without exposing the backing map."""
        return learner_id in self._rows

    def remove(self, learner_id):
        """Delete a learner and return the removed entity or None."""
        return self._rows.pop(learner_id, None)

    def values(self):
        """Return learners in insertion order."""
        return list(self._rows.values())

    def replace(self, learner):
        """Replace an existing learner row."""
        self._rows[learner.learner_id] = learner

    def size(self):
        """Return the number of indexed learners."""
        return len(self._rows)

    def counts(self):
        """Return active and paused population counts."""
        active = 0
        paused = 0
        for learner in self._rows.values():
            if learner.status == "active":
                active += 1
            else:
                paused += 1
        return active, paused

    def totals(self):
        """Return accumulated minutes, sessions, vocabulary and grammar."""
        minutes = 0
        sessions = 0
        vocab = 0
        grammar = 0
        for learner in self._rows.values():
            minutes += learner.minutes
            sessions += learner.sessions
            vocab += learner.vocab
            grammar += learner.grammar
        return minutes, sessions, vocab, grammar

    def snapshot(self, learner_id):
        """Return a detached entity copy for journaling."""
        from domain import clone_learner
        return clone_learner(self._rows.get(learner_id))
