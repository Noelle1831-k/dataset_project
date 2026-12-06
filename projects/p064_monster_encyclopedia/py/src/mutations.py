"""Add, update and defeat transitions with validation and invariant guards."""

import parser as P
import store as S


def _id_error(token):
    """Classify an id token as (value, code); code is None when valid."""
    value = P.parse_uint(token)
    if value is None:
        return None, "ARG"
    if value < 1 or value > 9999:
        return None, "DOMAIN"
    return value, None


def add_monster(state, args):
    """ADD: build a record, guarding arity, duplicates and capacity."""
    if len(args) != 9:
        return "ERR", "ARG", None
    mid, code = _id_error(args[0])
    if code is not None:
        return "ERR", code, None
    if not P.is_word(args[1], P.NAME_MAX):
        return "ERR", "ARG", None
    if not P.is_word(args[2], P.FAMILY_MAX):
        return "ERR", "ARG", None
    numbers = []
    bounds = ((1, 10), (1, 99999), (0, 9999), (0, 9999), (0, 9999))
    for index in range(5):
        raw = args[3 + index]
        value = P.parse_uint(raw)
        low, high = bounds[index]
        if value is None:
            return "ERR", "ARG", None
        if value < low or value > high:
            return "ERR", "DOMAIN", None
        numbers.append(value)
    if not P.is_word(args[8], P.WEAK_MAX):
        return "ERR", "ARG", None
    if S.find(state, mid) is not None:
        return "ERR", "DUP", None
    if S.is_full(state):
        return "ERR", "FULL", None
    mon = S.Monster(mid, args[1], args[2], numbers[0], numbers[1], numbers[2],
                    numbers[3], numbers[4], args[8])
    S.insert(state, mon)
    state["version"] += 1
    return "OK", "ADD %d %d" % (mid, S.threat_score(mon)), None


def _validate_value(field, raw):
    """Field-specific value gate returning (converted, code)."""
    if field in ("name", "family", "weakness"):
        limit = P.field_word_limit(field)
        if not P.is_word(raw, limit):
            return None, "ARG"
        return raw, None
    value = P.parse_uint(raw)
    low, high = P.field_bounds(field)
    if value is None:
        return None, "ARG"
    if value < low or value > high:
        return None, "DOMAIN"
    return value, None


def apply_update(mon, field, value):
    """Write a validated value onto a live record."""
    if field == "name":
        mon.name = value
    elif field == "family":
        mon.family = value
    elif field == "tier":
        mon.tier = value
    elif field == "hp":
        mon.hp = value
    elif field == "atk":
        mon.atk = value
    elif field == "def":
        mon.def_ = value
    elif field == "reward":
        mon.reward = value
    else:
        mon.weakness = value


def read_field(mon, field):
    """Render a field as a plain token for history snapshots."""
    if field == "name":
        return mon.name
    if field == "family":
        return mon.family
    if field == "tier":
        return str(mon.tier)
    if field == "hp":
        return str(mon.hp)
    if field == "atk":
        return str(mon.atk)
    if field == "def":
        return str(mon.def_)
    if field == "reward":
        return str(mon.reward)
    return mon.weakness


def update_monster(state, args):
    """UPDATE: locate, validate and snapshot the previous field value."""
    if len(args) != 3:
        return "ERR", "ARG", None
    mid, code = _id_error(args[0])
    if code is not None:
        return "ERR", code, None
    field = args[1]
    if not P.is_field(field):
        return "ERR", "FIELD", None
    mon = S.find(state, mid)
    if mon is None:
        return "ERR", "NOENT", None
    value, code = _validate_value(field, args[2])
    if code is not None:
        return "ERR", code, None
    record = {"op": "UPDATE", "mid": mid, "field": field,
              "old": read_field(mon, field)}
    apply_update(mon, field, value)
    state["version"] += 1
    return "OK", "UPDATE %d %s %s" % (mid, field, args[2]), record


def defeat_monster(state, args):
    """DEFEAT: once per record, accumulating the reward ledger."""
    if len(args) != 1:
        return "ERR", "ARG", None
    mid, code = _id_error(args[0])
    if code is not None:
        return "ERR", code, None
    mon = S.find(state, mid)
    if mon is None:
        return "ERR", "NOENT", None
    if mon.defeated:
        return "ERR", "ALREADY", None
    mon.defeated = True
    state["defeats"] += 1
    state["total_reward"] += mon.reward
    state["version"] += 1
    record = {"op": "DEFEAT", "mid": mid, "reward": mon.reward}
    payload = "DEFEAT %d %d %d" % (mid, mon.reward, state["total_reward"])
    return "OK", payload, record
