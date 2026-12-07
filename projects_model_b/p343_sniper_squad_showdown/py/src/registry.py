"""Indexed operative repository with aggregate counters."""


class Registry:
    """Dictionary-backed store keyed by squad identifier."""

    def __init__(self):
        self._rows = {}
        self._order = []

    def count(self):
        """Number of enlisted operatives."""
        return len(self._order)

    def has(self, oid):
        """Membership test that never raises for unknown identifiers."""
        return oid in self._rows

    def get(self, oid):
        """Lookup returning None instead of raising."""
        return self._rows.get(oid)

    def insert(self, operative):
        """Insert a fresh operative; False when the identifier exists."""
        if operative.oid in self._rows:
            return False
        self._rows[operative.oid] = operative
        self._order.append(operative.oid)
        return True

    def all_ids(self):
        """Insertion-ordered identifier list."""
        return list(self._order)

    def all_rows(self):
        """Insertion-ordered operative list."""
        return [self._rows[oid] for oid in self._order]

    def status_counts(self):
        """Return (ready, deployed, kia) counters in one pass."""
        ready = 0
        deployed = 0
        kia = 0
        for row in self.all_rows():
            if row.status == "READY":
                ready += 1
            elif row.status == "DEPLOYED":
                deployed += 1
            else:
                kia += 1
        return (ready, deployed, kia)

    def totals(self):
        """Return (shots, hits, score) accumulated across the squad."""
        shots = 0
        hits = 0
        score = 0
        for row in self.all_rows():
            shots += row.shots
            hits += row.hits
            score += row.score
        return (shots, hits, score)

    def best_by_score(self):
        """Highest-score operative, ties broken by identifier ascending."""
        best = None
        for row in self.all_rows():
            if best is None:
                best = row
            elif row.score > best.score:
                best = row
            elif row.score == best.score and row.oid < best.oid:
                best = row
        return best
