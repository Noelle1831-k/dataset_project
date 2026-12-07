"""Indexed character repository and roster aggregate counters."""

from lexer import Fault


class Registry:
    """Insertion-ordered index keyed by character id."""

    __slots__ = ("items", "mutations")

    def __init__(self):
        self.items = {}
        self.mutations = 0

    def add(self, character):
        if character.cid in self.items:
            raise Fault("DUPLICATE")
        self.items[character.cid] = character
        self.mutations += 1

    def get(self, cid):
        character = self.items.get(cid)
        if character is None:
            raise Fault("NOT_FOUND")
        return character

    def note_mutation(self):
        """Count state changes so reports can expose churn volume."""
        self.mutations += 1

    def size(self):
        return len(self.items)

    def ordered(self):
        """Roster view sorted by id, independent of insertion order."""
        return [self.items[key] for key in sorted(self.items)]

    def role_counts(self):
        """Aggregate character counts per role for the roster report."""
        counts = {}
        for character in self.items.values():
            counts[character.role] = counts.get(character.role, 0) + 1
        return counts

    def roles_present(self):
        """Role names currently represented, sorted ascending."""
        return sorted(self.role_counts())

    def members_of(self, role):
        """Every roster member matching one role, sorted by id."""
        return [item for item in self.ordered() if item.role == role]
