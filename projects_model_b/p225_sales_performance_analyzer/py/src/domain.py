"""Domain entities, status constants and invariant checks."""

from dataclasses import dataclass

from lexer import MAX_AMOUNT, MAX_UNITS, LexError, decode_choice, decode_int, decode_name

REGIONS = ("NORTH", "SOUTH", "EAST", "WEST")
STATUSES = ("OPEN", "CLOSED", "REFUNDED")
SORT_KEYS = ("amount", "units", "id", "rep")
MAX_DEALS = 128


@dataclass
class Deal:
    """A single sales opportunity tracked by the registry."""

    deal_id: str
    rep: str
    region: str
    amount: int
    units: int
    status: str = "OPEN"

    def is_open(self):
        """True when the deal can still be closed."""
        return self.status == "OPEN"

    def is_closed(self):
        """True when the deal currently contributes realized revenue."""
        return self.status == "CLOSED"

    def key(self):
        """Canonical identity used by every index."""
        return self.deal_id


def build_deal(fields):
    """Validate a decoded REGISTER payload and materialize a Deal."""
    deal_id = decode_name(fields["id"], "id")
    rep = decode_name(fields["rep"], "rep")
    region = decode_choice(fields["region"], REGIONS, "region")
    amount = decode_int(fields["amount"], 0, MAX_AMOUNT, "amount")
    units = decode_int(fields["units"], 1, MAX_UNITS, "units")
    return Deal(deal_id, rep, region, amount, units)


def clone_deal(deal):
    """Copy a deal so journal snapshots never alias live state."""
    return Deal(deal.deal_id, deal.rep, deal.region, deal.amount, deal.units, deal.status)


def assert_transition(deal, expected, error="ERR BAD_STATE"):
    """Guard a status transition and raise the domain error when violated."""
    if deal.status != expected:
        raise LexError(error, "state:" + deal.status)
    return deal


def region_rank(region):
    """Stable ordinal for a region, used by deterministic tie-breaking."""
    return REGIONS.index(region)


def status_weight(status):
    """Higher weight means the deal is further along its life cycle."""
    return STATUSES.index(status)
