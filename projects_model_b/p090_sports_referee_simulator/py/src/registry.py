"""Indexed team repository and aggregate counters bound to one match."""
from domain import DISC_MAX


class Registry:
    """Lookup table over the match teams plus rollup counters."""

    def __init__(self):
        self._order = []
        self._teams = {}
        self._bound = False

    def bind(self, match):
        """Attach the registry to a match and index its teams."""
        self._order = match.ids()
        self._teams = {ident: match.teams[ident] for ident in self._order}
        self._bound = True

    def reset(self):
        """Drop the current binding (used before INIT)."""
        self._order = []
        self._teams = {}
        self._bound = False

    def lookup(self, ident):
        """Return the indexed team for an identifier or None."""
        if ident is None:
            return None
        return self._teams.get(ident)

    def ids(self):
        """Return the ordered set of indexed team identifiers."""
        return list(self._order)

    def has(self, ident):
        """Membership test that never raises on a missing id."""
        return ident in self._teams

    def counter(self):
        """Aggregate per-team counters used by the metrics rollup."""
        return {
            "teams": len(self._order),
            "flags": sum(t.cards + t.fouls + t.times + t.offsides for t in self._teams.values()),
            "discipline": sum(t.discipline for t in self._teams.values()),
            "cards": sum(t.cards for t in self._teams.values()),
            "goals": sum(t.goals for t in self._teams.values()),
        }

    def pair(self):
        """Return the two team objects in home/away order."""
        return [self._teams[ident] for ident in self._order]

    def discipline_values(self):
        """Return sorted discipline vector for statistical reduction."""
        values = [t.discipline for t in self._teams.values()]
        values.sort()
        return values

    def saturated(self):
        """Count teams whose discipline hit the basis-point ceiling."""
        return sum(1 for t in self._teams.values() if t.discipline >= DISC_MAX)

    def top(self):
        """Highest-discipline team, lexicographic id tie-break."""
        if not self._order:
            return None
        best = None
        for ident in self._order:
            team = self._teams[ident]
            key = (-team.discipline, ident)
            if best is None or key < best[0]:
                best = (key, ident)
        return best[1] if best is not None else None
