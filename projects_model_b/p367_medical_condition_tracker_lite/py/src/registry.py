"""Indexed condition repository and aggregate counters."""

from domain import band_for, HIGH, LOW, MODERATE


class Registry:
    """A compact id-indexed repository with deterministic enumeration."""

    def __init__(self):
        self._items = {}

    def count(self):
        return len(self._items)

    def get(self, identifier):
        return self._items.get(identifier)

    def contains(self, identifier):
        return identifier in self._items

    def insert(self, condition):
        if condition.id in self._items:
            return False
        self._items[condition.id] = condition
        return True

    def replace(self, condition):
        """Insert or overwrite a record, used by rollback replay."""
        self._items[condition.id] = condition
        return True

    def remove(self, identifier):
        if identifier not in self._items:
            return False
        del self._items[identifier]
        return True

    def all_records(self):
        """Return records ordered by id for stable non-ranked views."""
        return [self._items[key] for key in sorted(self._items.keys())]

    def totals(self):
        """Scan once to produce registry-wide aggregate counters."""
        result = {
            "count": 0,
            "logs": 0,
            "minutes": 0,
            "severity_sum": 0,
            "high": 0,
            "moderate": 0,
            "low": 0,
        }
        for record in self._items.values():
            result["count"] += 1
            result["logs"] += record.symptom_count()
            result["minutes"] += record.symptom_minutes_sum()
            result["severity_sum"] += record.severity
            band = band_for(record.severity)
            if band == HIGH:
                result["high"] += 1
            elif band == MODERATE:
                result["moderate"] += 1
            elif band == LOW:
                result["low"] += 1
        return result
