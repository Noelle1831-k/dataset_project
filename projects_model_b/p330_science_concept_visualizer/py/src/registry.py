"""Indexed in-memory repository for science concept records."""
from domain import DomainError


class Registry:
    """Owns concept records and the monotonic insertion sequence."""

    def __init__(self):
        self._items = {}
        self._next_seq = 0

    def allocate_seq(self):
        """Reserve a new insertion sequence number."""
        self._next_seq += 1
        return self._next_seq

    def count(self):
        """Return the number of stored concepts."""
        return len(self._items)

    def contains(self, concept_id):
        """Return whether an identifier currently exists."""
        return concept_id in self._items

    def add(self, concept):
        """Insert a new concept, rejecting duplicate identifiers."""
        if concept.concept_id in self._items:
            raise DomainError("EXISTS")
        self._items[concept.concept_id] = concept

    def put(self, concept):
        """Insert or replace a concept during normal updates or replay."""
        self._items[concept.concept_id] = concept

    def get(self, concept_id):
        """Return a concept or None when it is absent."""
        return self._items.get(concept_id)

    def remove(self, concept_id):
        """Delete and return a concept, or return None when absent."""
        return self._items.pop(concept_id, None)

    def all_items(self):
        """Return records in insertion order for deterministic scans."""
        return sorted(self._items.values(), key=lambda item: item.seq)

    def field_count(self):
        """Count distinct scientific fields represented in the repository."""
        return len({item.field_name for item in self._items.values()})

    def snapshot(self):
        """Return a shallow list copy of all current records."""
        return list(self._items.values())
