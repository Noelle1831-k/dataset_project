"""Predicate filtering, multi-key sorting and top-K ranking."""

import domain
import lexer
from domain import DomainError, MAX_DAY


def parse_period(text):
    """Decode all / range:LO:HI / tail:N into a period descriptor."""
    if text == "all":
        return {"mode": "all", "lo": 0, "hi": MAX_DAY, "n": 0}
    if text.startswith("range:"):
        parts = text.split(":")
        if len(parts) != 3:
            raise DomainError("BAD_ARG")
        low = lexer.decode_int(parts[1], 0, MAX_DAY)
        high = lexer.decode_int(parts[2], 0, MAX_DAY)
        if low > high:
            raise DomainError("BAD_ARG")
        return {"mode": "range", "lo": low, "hi": high, "n": 0}
    if text.startswith("tail:"):
        count = lexer.decode_int(text[5:], 1, MAX_DAY)
        return {"mode": "tail", "lo": 0, "hi": MAX_DAY, "n": count}
    raise DomainError("BAD_ARG")


def select_entries(entries, spec):
    """Filter the ledger by an inclusive day window."""
    if spec["mode"] == "all":
        low, high = spec["lo"], spec["hi"]
    elif spec["mode"] == "range":
        low, high = spec["lo"], spec["hi"]
    else:
        if not entries:
            return []
        newest = max(entry["day"] for entry in entries.values())
        low = newest - spec["n"] + 1
        if low < 0:
            low = 0
        high = newest
    return [
        entry
        for entry in entries.values()
        if entry["day"] >= low and entry["day"] <= high
    ]


def spend_rows(entries):
    """Aggregate expense cents per category, descending with key tie-break."""
    totals = {}
    for entry in entries.values():
        if entry["kind"] == "expense":
            totals[entry["cat"]] = totals.get(entry["cat"], 0) + entry["amt"]
    rows = [{"key": key, "value": value} for key, value in totals.items()]
    rows.sort(key=lambda row: (-row["value"], row["key"]))
    return rows


def util_rows(registry):
    """Budget utilisation basis points per configured category."""
    rows = []
    for category, budget in registry.budgets.items():
        spend = registry.category_spend(category)
        rows.append(
            {"key": category, "value": domain.util_bp(spend, budget["limit"])}
        )
    rows.sort(key=lambda row: (-row["value"], row["key"]))
    return rows


def funded_rows(registry):
    """Goal funding totals, descending with goal-id tie-break."""
    rows = [
        {"key": goal_id, "value": goal["funded"]}
        for goal_id, goal in registry.goals.items()
    ]
    rows.sort(key=lambda row: (-row["value"], row["key"]))
    return rows


def top_k(rows, requested):
    """Trim a ranked row list to at most `requested` entries."""
    keep = domain.clamp_top(requested, len(rows))
    return rows[:keep]
