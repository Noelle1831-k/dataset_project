"""Predicate scans, multi-key ordering, and bounded result pages."""

from domain import FACTIONS, unit_line
from lexer import optional_int, optional_token, parse_token, require

SORT_MODES = ("power", "supply", "x", "y", "id")
STATUS_MODES = ("ANY", "ACTIVE", "ROUTED")


def sort_key(unit, mode):
    """Return a total-order key with stable domain tie-breakers."""
    if mode == "power":
        return (-unit.power, -unit.supply, unit.x, unit.y, unit.uid)
    if mode == "supply":
        return (-unit.supply, -unit.power, unit.x, unit.y, unit.uid)
    if mode == "x":
        return (unit.x, unit.y, -unit.power, -unit.supply, unit.uid)
    if mode == "y":
        return (unit.y, unit.x, -unit.power, -unit.supply, unit.uid)
    return (unit.uid, 0, 0, 0, 0)


def matches(unit, faction, min_power, status):
    """Evaluate the composable filter predicate in short-circuit order."""
    if unit.faction != faction:
        return False
    if unit.power < min_power:
        return False
    if status != "ANY" and unit.status != status:
        return False
    return True


class SearchService:
    """Read-only selection engine over the repository."""

    def filter(self, repo, fields):
        """Filter, order, and cap units for a compact board query."""
        require(fields, ("faction",))
        faction = parse_token(fields["faction"])
        if faction not in FACTIONS:
            from lexer import LexError
            raise LexError("BAD_ARG")
        min_power = optional_int(fields, "min_power", 0, 0, 1000)
        status = optional_token(fields, "status", "ACTIVE", STATUS_MODES)
        mode = optional_token(fields, "sort", "power", SORT_MODES)
        limit = optional_int(fields, "limit", 5, 1, 50)
        selected = [unit for unit in repo.all_units()
                    if matches(unit, faction, min_power, status)]
        selected.sort(key=lambda unit: sort_key(unit, mode))
        shown = selected[:limit]
        lines = [f"RESULT count={len(selected)} shown={len(shown)}"]
        lines.extend(unit_line(unit) for unit in shown)
        return lines
