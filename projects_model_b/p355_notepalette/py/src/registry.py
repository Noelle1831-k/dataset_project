"""Indexed in-memory repository for palette entities."""


class Registry:
    """Owns palettes and exposes deterministic lookups and counters."""

    def __init__(self):
        self._palettes = {}

    def add(self, palette):
        """Insert a new palette under its identifier."""
        self._palettes[palette.pid] = palette

    def get(self, pid):
        """Look up a palette, returning None for an unknown id."""
        return self._palettes.get(pid)

    def has(self, pid):
        """Report whether an identifier is already registered."""
        return pid in self._palettes

    def remove(self, pid):
        """Drop a palette from the repository."""
        self._palettes.pop(pid, None)

    def values(self):
        """Return all palette objects in insertion order."""
        return list(self._palettes.values())

    def ids(self):
        """Return identifiers sorted lexicographically for stable ties."""
        return sorted(self._palettes.keys())

    def size(self):
        """Count registered palettes."""
        return len(self._palettes)

    def total_colors(self):
        """Sum the swatch counts across all notebooks."""
        return sum(len(p.colors) for p in self._palettes.values())
