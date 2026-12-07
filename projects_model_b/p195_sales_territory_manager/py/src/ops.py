"""Stateful territory operations, policy checks and undo application."""

from lexer import parse_uint, parse_enum, normalize_region, STATUS_VALUES
from domain import make_representative, make_territory


class OpsError(Exception):
    """A recoverable command-level error carrying a canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies mutations to the repository and records undo snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _save(self, kind, territory_id, before):
        if not self.journal.record(kind, territory_id, before):
            raise OpsError("CAPACITY")

    def register(self, rep_id, name, region, quota_text):
        """Create a representative after validating the quota and fields."""
        quota = parse_uint(quota_text)
        if quota is None:
            raise OpsError("ARG")
        try:
            rep = make_representative(rep_id, name, region, quota)
        except ValueError:
            raise OpsError("ARG")
        if not self.registry.add_representative(rep):
            raise OpsError("DUPLICATE")
        return "OK REGISTERED {} {} {}".format(rep.rep_id, rep.region, rep.quota)

    def assign(self, territory_id, rep_id, region, potential_text, target_text):
        """Create a territory or replace its assignment while retaining actual sales."""
        potential = parse_uint(potential_text)
        target = parse_uint(target_text)
        if potential is None or target is None or target < 1:
            raise OpsError("ARG")
        if self.registry.get_representative(rep_id) is None:
            raise OpsError("NOT_FOUND")
        current = self.registry.get_territory(territory_id)
        actual = current.actual if current is not None else 0
        try:
            territory = make_territory(territory_id, rep_id, region, potential, target, actual)
        except ValueError:
            raise OpsError("ARG")
        if current is None:
            self._save("create", territory_id, None)
            verb = "ASSIGNED"
        else:
            self._save("update", territory_id, current.copy())
            verb = "REASSIGNED"
        self.registry.put_territory(territory)
        return "OK {} {} {} {} {} {} {}".format(
            verb, territory_id, territory.rep_id, territory.region,
            potential, target, actual
        )

    def update(self, territory_id, changes):
        """Apply validated key/value changes to an existing territory."""
        current = self.registry.get_territory(territory_id)
        if current is None:
            raise OpsError("NOT_FOUND")
        candidate = current.copy()
        for key, value in changes:
            if key == "region":
                region = normalize_region(value)
                if region is None:
                    raise OpsError("ARG")
                candidate.region = region
            elif key == "rep":
                if self.registry.get_representative(value) is None:
                    raise OpsError("NOT_FOUND")
                candidate.rep_id = value
            elif key in ("potential", "target", "actual"):
                number = parse_uint(value)
                if number is None or (key == "target" and number < 1):
                    raise OpsError("ARG")
                setattr(candidate, key, number)
            elif key == "status":
                status = parse_enum(value, STATUS_VALUES)
                if status is None:
                    raise OpsError("ARG")
                candidate.status = status
            else:
                raise OpsError("ARG")
        self._save("update", territory_id, current.copy())
        self.registry.put_territory(candidate)
        return "OK UPDATED {} {} {} {} {} {} {}".format(
            candidate.territory_id, candidate.rep_id, candidate.region,
            candidate.potential, candidate.target, candidate.actual, candidate.status
        )

    def remove(self, territory_id):
        """Delete a territory and retain its snapshot for rollback."""
        current = self.registry.get_territory(territory_id)
        if current is None:
            raise OpsError("NOT_FOUND")
        self._save("delete", territory_id, current.copy())
        self.registry.discard_territory(territory_id)
        return "OK REMOVED {}".format(territory_id)

    def rollback(self, steps):
        """Replay undo records in LIFO order; refuse an over-long request."""
        available = self.journal.available()
        if steps < 0 or steps > available:
            raise OpsError("EMPTY")
        for kind, territory_id, before in self.journal.pop_steps(steps):
            if kind == "create":
                self.registry.discard_territory(territory_id)
            elif before is not None:
                self.registry.put_territory(before)
        return "OK ROLLBACK {} {}".format(steps, self.journal.available())
