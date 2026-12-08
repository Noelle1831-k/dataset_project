from dataclasses import dataclass
from lexer import LexError, bounded_int, require_keys

KINDS = ("EDGE", "CORE", "DB", "IOT", "USER")
STATES = ("OPEN", "ACKED", "SUPPRESSED")
REGISTER_KEYS = ("id", "ip", "zone", "kind", "risk")


@dataclass
class Node:
    id: str
    ip: str
    zone: str
    kind: str
    risk: int
    state: str = "OPEN"

    def copy(self):
        return Node(self.id, self.ip, self.zone, self.kind, self.risk, self.state)


def valid_token(text, limit=32):
    return 1 <= len(text) <= limit and all(c.isalnum() or c in "_-" for c in text)


def valid_ipv4(text):
    parts = text.split(".")
    if len(parts) != 4:
        return False
    return all(p.isdigit() and (len(p) == 1 or p[0] != "0") and int(p) <= 255 for p in parts)


def severity(risk, state):
    if state == "SUPPRESSED" or risk < 750:
        return "NONE"
    return "CRITICAL" if risk >= 900 else "HIGH"


def node_from_pairs(pairs):
    require_keys(pairs, REGISTER_KEYS, REGISTER_KEYS)
    node_id = pairs["id"]
    if not valid_token(node_id):
        raise LexError("BAD_VALUE")
    if not valid_token(pairs["zone"], 16):
        raise LexError("BAD_VALUE")
    if not valid_ipv4(pairs["ip"]):
        raise LexError("BAD_VALUE")
    kind = pairs["kind"].upper()
    if kind not in KINDS:
        raise LexError("BAD_VALUE")
    return Node(node_id, pairs["ip"], pairs["zone"], kind,
                bounded_int(pairs["risk"], "risk", 0, 1000), "OPEN")


def parse_state(raw):
    state = raw.upper()
    if state not in STATES:
        raise LexError("BAD_VALUE")
    return state
