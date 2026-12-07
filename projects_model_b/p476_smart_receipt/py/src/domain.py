"""Receipt entity construction, mutation and canonical rendering."""
from dataclasses import dataclass, replace

from lexer import (CATEGORIES, InputError, check_fields, parse_category, parse_int,
                   valid_date, validate_id, validate_merchant)

REQUIRED_FIELDS = ("id", "merchant", "category", "amount", "date")
UPDATE_FIELDS = ("merchant", "category", "amount", "date")
ALLOWED_FIELDS = REQUIRED_FIELDS


@dataclass(frozen=True)
class Receipt:
    """An immutable digitized receipt record."""

    id: str
    merchant: str
    category: str
    amount: int
    date: int


def category_rank(value):
    """Return the stable report ordering position for a category."""
    return CATEGORIES.index(value)


def make_receipt(fields):
    """Build a fully validated receipt from registration fields."""
    check_fields(fields, REQUIRED_FIELDS, ALLOWED_FIELDS)
    identifier = validate_id(fields["id"])
    merchant = validate_merchant(fields["merchant"])
    category = parse_category(fields["category"])
    amount = parse_int(fields["amount"], 0, 100000000)
    date = parse_int(fields["date"], 20000101, 21001231)
    if not valid_date(date):
        raise InputError("BAD_ARG")
    return Receipt(identifier, merchant, category, amount, date)


def apply_update(base, fields):
    """Return a new receipt after validating a partial update."""
    if "id" not in fields:
        raise InputError("BAD_ARG")
    check_fields(fields, ("id",), ("id",) + UPDATE_FIELDS)
    if fields["id"] != base.id:
        raise InputError("BAD_ARG")
    if not any(key in fields for key in UPDATE_FIELDS):
        raise InputError("BAD_ARG")
    values = {"merchant": base.merchant, "category": base.category,
              "amount": base.amount, "date": base.date}
    if "merchant" in fields:
        values["merchant"] = validate_merchant(fields["merchant"])
    if "category" in fields:
        values["category"] = parse_category(fields["category"])
    if "amount" in fields:
        values["amount"] = parse_int(fields["amount"], 0, 100000000)
    if "date" in fields:
        values["date"] = parse_int(fields["date"], 20000101, 21001231)
        if not valid_date(values["date"]):
            raise InputError("BAD_ARG")
    return replace(base, **values)


def format_money(cents):
    """Render non-negative integer cents with exactly two decimal places."""
    return "{}.{:02d}".format(cents // 100, cents % 100)


def receipt_line(receipt):
    """Render a canonical single-line receipt row."""
    return "REC id={} merchant={} category={} amount={} date={}".format(
        receipt.id, receipt.merchant, receipt.category,
        format_money(receipt.amount), receipt.date)
