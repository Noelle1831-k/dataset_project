"""SecurePort domain entities and invariants."""
from dataclasses import dataclass

PROTOCOLS = ("TCP", "UDP")
TIERS = ("TRUSTED", "GUEST", "UNKNOWN")
FIELDS = ("PORT", "PROTO", "PEER", "TIER", "RISK")
BLOCK_THRESHOLD = 700


@dataclass
class Entry:
    """One monitored network-port authorization record."""
    ident: str
    port: int
    proto: str
    peer: str
    tier: str
    risk: int
    active: bool = True

    def blocked(self):
        """Return whether the record crosses the fixed risk boundary."""
        return self.risk >= BLOCK_THRESHOLD

    def clone(self):
        """Return an independent copy for journal snapshots."""
        return Entry(self.ident, self.port, self.proto, self.peer, self.tier, self.risk, self.active)


def valid_ident(token):
    """Identifiers are non-empty uppercase-safe tokens of bounded length."""
    return bool(token) and len(token) <= 32 and token.isprintable()


def make_entry(ident, port, proto, peer, tier, risk):
    """Build a validated entry, returning None on any invariant failure."""
    proto = proto.upper()
    tier = tier.upper()
    if not valid_ident(ident) or port is None or proto not in PROTOCOLS:
        return None
    if not peer or len(peer) > 64 or tier not in TIERS or risk is None:
        return None
    return Entry(ident, port, proto, peer, tier, risk)


def update_entry(entry, field, raw):
    """Apply one field update in place and report argument validity."""
    field = field.upper()
    if field not in FIELDS:
        return False
    if field == "PEER":
        if not raw or len(raw) > 64:
            return False
        entry.peer = raw
        return True
    if field == "PROTO":
        value = raw.upper()
        if value not in PROTOCOLS:
            return False
        entry.proto = value
        return True
    if field == "TIER":
        value = raw.upper()
        if value not in TIERS:
            return False
        entry.tier = value
        return True
    from lexer import parse_int
    bounds = (0, 65535) if field == "PORT" else (0, 1000)
    value = parse_int(raw, *bounds)
    if value is None:
        return False
    if field == "PORT":
        entry.port = value
    else:
        entry.risk = value
    return True
