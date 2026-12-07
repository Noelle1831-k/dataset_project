"""Predicate filtering, range scans and deterministic multi-key ranking."""


class SearchIndex:
    """Queries over the journal plus leaderboard helpers over teams."""

    def __init__(self, journal):
        self.journal = journal

    def count(self, field, value):
        """Count journal entries whose field equals value."""
        entries = self.journal.entries()
        hits = 0
        for entry in entries:
            if field == "kind" and entry["kind"] == value:
                hits += 1
            elif field == "team" and entry["team"] == value:
                hits += 1
            elif field == "mode" and entry["mode"] == value:
                hits += 1
        return hits

    def scan_range(self, low, high):
        """Count entries whose tick falls inside the inclusive band."""
        hits = 0
        for entry in self.journal.entries():
            if low <= entry["tick"] <= high:
                hits += 1
        return hits

    def ranked(self, registry, limit):
        """Top-K teams ordered by discipline desc then id asc."""
        if limit <= 0:
            return []
        rows = []
        for ident in registry.ids():
            team = registry.lookup(ident)
            rows.append((-team.discipline, ident, team.goals))
        rows.sort()
        return rows[:limit]

    def render_ranked(self, rows):
        """Format ranked rows as space separated ident:discipline tokens."""
        parts = []
        for row in rows:
            parts.append("%s:%d" % (row[1], -row[0]))
        return " ".join(parts)

    def predicate_count(self, field, value, registry):
        """Cross-check a query against live team aggregates."""
        if field == "team" and registry.has(value):
            team = registry.lookup(value)
            return team.cards + team.fouls
        if field == "kind" and value in ("FLAG", "STEP", "INIT", "UNDO"):
            return self.count("kind", value)
        return self.count(field, value)

    def matches(self, field, value, registry):
        """Boolean guard used by the router before running a query."""
        if field not in ("kind", "team", "mode"):
            return False
        if field == "team":
            return registry.has(value)
        if field == "mode":
            return value in ("LENIENT", "STANDARD", "STRICT")
        return value in ("FLAG", "STEP", "INIT", "UNDO")
