"""Indexed character repository with cloneable aggregate snapshots."""


class Registry:
    """Maintains insertion-order character entities and simple counters."""

    def __init__(self):
        self._characters = {}
        self.created_total = 0
        self.removed_total = 0

    def add(self, character):
        """Insert a new entity, returning False when the id already exists."""
        if character.ident in self._characters:
            return False
        self._characters[character.ident] = character
        self.created_total += 1
        return True

    def get(self, ident):
        """Return the character for an id, or None when it is absent."""
        return self._characters.get(ident)

    def remove(self, ident):
        """Remove an id and report whether an entity was actually deleted."""
        if ident not in self._characters:
            return False
        del self._characters[ident]
        self.removed_total += 1
        return True

    def all(self):
        """Return entities in deterministic ascending-id order."""
        return [self._characters[key] for key in sorted(self._characters)]

    def count(self):
        """Return the number of currently registered characters."""
        return len(self._characters)

    def snapshot(self):
        """Clone every sheet into a detached dictionary for history replay."""
        return {key: value.clone() for key, value in self._characters.items()}

    def restore(self, snapshot):
        """Replace all current entities with a prior cloned snapshot."""
        self._characters = {key: value.clone() for key, value in snapshot.items()}
