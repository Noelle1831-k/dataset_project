"""Domain entities, constants and command-shape builders."""
from lexer import LexError, check_keys, parse_int, word

STATUS_ACTIVE = "ACTIVE"
SORTS = ("spent", "budget", "id", "name")
ORDERS = ("asc", "desc")
MAX_MONEY = 1_000_000_000
MAX_FILTER = 1_000_000_000_000


def category(raw):
    """Categories are case-insensitive and canonicalized to upper case."""
    return word(raw.upper(), 1, 12)


def validate_register(pairs):
    check_keys(pairs, ("id", "name", "income", "savings"))
    return {
        "id": word(pairs["id"], 1, 12),
        "name": word(pairs["name"], 1, 24),
        "income": parse_int(pairs["income"], 1, MAX_MONEY),
        "savings": parse_int(pairs["savings"], 0, 10_000),
    }


def build_user(pairs):
    """Build a canonical user entity with empty envelopes and ledger."""
    fields = validate_register(pairs)
    return {
        "id": fields["id"],
        "name": fields["name"],
        "income": fields["income"],
        "savings": fields["savings"],
        "status": STATUS_ACTIVE,
        "budgets": {},
        "spends": {},
    }


def validate_budget(pairs):
    check_keys(pairs, ("id", "category", "limit"))
    return (word(pairs["id"], 1, 12), category(pairs["category"]),
            parse_int(pairs["limit"], 0, MAX_MONEY))


def validate_spend(pairs):
    check_keys(pairs, ("id", "category", "amount"))
    return (word(pairs["id"], 1, 12), category(pairs["category"]),
            parse_int(pairs["amount"], 1, MAX_MONEY))


def validate_rollback(pairs):
    check_keys(pairs, ("id", "steps"))
    return word(pairs["id"], 1, 12), parse_int(pairs["steps"], 1, 1000)


def validate_filter(pairs):
    check_keys(pairs, ("category",), ("min", "max", "sort", "order"))
    result = {
        "category": category(pairs["category"]),
        "min": parse_int(pairs.get("min", "0"), 0, MAX_FILTER),
        "max": parse_int(pairs.get("max", str(MAX_FILTER)), 0, MAX_FILTER),
        "sort": pairs.get("sort", "spent"),
        "order": pairs.get("order", "asc"),
    }
    if result["sort"] not in SORTS or result["order"] not in ORDERS:
        raise LexError("ARG")
    if result["min"] > result["max"]:
        raise LexError("RANGE")
    return result


def validate_top(pairs):
    check_keys(pairs, ("n",), ("category",))
    result = {"n": parse_int(pairs["n"], 1, 50), "category": None}
    if "category" in pairs:
        result["category"] = category(pairs["category"])
    return result
