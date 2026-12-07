"""Indexed province repository and aggregate counters."""

from domain import DomainError


class Registry:
    """Stores provinces by id and exposes deterministic snapshots."""

    def __init__(self):
        self.items = {}

    def __len__(self):
        return len(self.items)

    def add(self, province):
        """Insert a new province, rejecting duplicate identifiers."""
        if province.pid in self.items:
            raise DomainError("EXISTS")
        self.items[province.pid] = province

    def require(self, pid):
        """Look up a province or raise the canonical not-found error."""
        province = self.items.get(pid)
        if province is None:
            raise DomainError("NOT_FOUND")
        return province

    def ordered(self):
        """Return live provinces sorted by ascending id."""
        return [self.items[pid] for pid in sorted(self.items)]

    def capture(self):
        """Create an independent field-by-field snapshot."""
        return [province.clone() for province in self.ordered()]

    def restore(self, snapshot):
        """Replace live state with clones from a journal snapshot."""
        self.items = {province.pid: province.clone() for province in snapshot}

    def owner_rollup(self):
        """Aggregate province count and garrison for every owner."""
        rows = {owner: [0, 0] for owner in (0, 1, 2)}
        for province in self.ordered():
            row = rows[province.owner]
            row[0] += 1
            row[1] += province.garrison
        return rows

    def totals(self):
        """Sum the three integer province resources."""
        garrison = resource = tech = 0
        for province in self.ordered():
            garrison += province.garrison
            resource += province.resource
            tech += province.tech
        return garrison, resource, tech
