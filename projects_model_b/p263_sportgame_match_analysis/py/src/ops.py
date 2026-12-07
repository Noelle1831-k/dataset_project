"""Stateful match operations, policy guards and threshold checks."""

import domain
import lexer

REGISTER_KEYS = ("match", "sport", "home", "away")
RECORD_KEYS = ("match", "goals", "assists", "minutes")
UPDATE_KEYS = ("match", "field", "value", "mode")
REMOVE_KEYS = ("match",)


def _fail(code):
    """Uniform error envelope consumed by the router."""
    return False, ["ERR " + code]


def _missing(pairs, required):
    """Return True when any required key is absent."""
    for key in required:
        if key not in pairs:
            return True
    return False


def register(reg, jrn, pairs):
    """Create a pending match and journal its prior absence."""
    bad = lexer.reject_unknown_keys(pairs, REGISTER_KEYS)
    if bad:
        return _fail(bad)
    if _missing(pairs, REGISTER_KEYS):
        return _fail("MISSING_FIELD")
    if not lexer.valid_id(pairs["match"]):
        return _fail("BAD_ARG")
    sport = lexer.normalize_word(pairs["sport"])
    home = lexer.normalize_word(pairs["home"])
    away = lexer.normalize_word(pairs["away"])
    if not (lexer.valid_word(sport) and lexer.valid_word(home) and lexer.valid_word(away)):
        return _fail("BAD_ARG")
    match_id = lexer.normalize_id(pairs["match"])
    if reg.has(match_id):
        return _fail("DUPLICATE_ID")
    jrn.push(reg.snapshot_of(match_id))
    match = domain.build_match(match_id, sport, home, away)
    reg.add(match)
    line = "OK REGISTERED %s sport=%s home=%s away=%s" % (match_id, sport, home, away)
    return True, [line]


def record(reg, jrn, pairs):
    """Attach the full metric set to a pending match."""
    bad = lexer.reject_unknown_keys(pairs, RECORD_KEYS)
    if bad:
        return _fail(bad)
    if _missing(pairs, RECORD_KEYS):
        return _fail("MISSING_FIELD")
    if not lexer.valid_id(pairs["match"]):
        return _fail("BAD_ARG")
    values = {}
    for field in domain.METRIC_FIELDS:
        val = lexer.parse_int(pairs[field])
        if val is None:
            return _fail("BAD_INT")
        if val < 0 or val > domain.FIELD_LIMITS[field]:
            return _fail("RANGE")
        values[field] = val
    match_id = lexer.normalize_id(pairs["match"])
    match = reg.get(match_id)
    if match is None:
        return _fail("NOT_FOUND")
    if domain.is_recorded(match):
        return _fail("STATE_CONFLICT")
    jrn.push(reg.snapshot_of(match_id))
    for field in domain.METRIC_FIELDS:
        domain.apply_metric(match, field, values[field])
    score = domain.performance_score(match)
    line = "OK RECORDED %s goals=%d assists=%d minutes=%d score=%d" % (
        match_id, values["goals"], values["assists"], values["minutes"], score)
    return True, [line]


def update(reg, jrn, pairs):
    """Set or delta-adjust one metric on a recorded match."""
    bad = lexer.reject_unknown_keys(pairs, UPDATE_KEYS)
    if bad:
        return _fail(bad)
    if _missing(pairs, ("match", "field", "value")):
        return _fail("MISSING_FIELD")
    if not lexer.valid_id(pairs["match"]):
        return _fail("BAD_ARG")
    field = pairs["field"].lower()
    if field not in domain.METRIC_FIELDS:
        return _fail("UNKNOWN_FIELD")
    value = lexer.parse_int(pairs["value"])
    if value is None:
        return _fail("BAD_INT")
    mode = pairs.get("mode", "set").lower()
    if mode not in ("set", "delta"):
        return _fail("BAD_ARG")
    match_id = lexer.normalize_id(pairs["match"])
    match = reg.get(match_id)
    if match is None:
        return _fail("NOT_FOUND")
    if not domain.is_recorded(match):
        return _fail("STATE_CONFLICT")
    limit = domain.FIELD_LIMITS[field]
    new_value = match[field] + value if mode == "delta" else value
    if new_value < 0 or new_value > limit:
        return _fail("RANGE")
    jrn.push(reg.snapshot_of(match_id))
    match[field] = new_value
    score = domain.performance_score(match)
    line = "OK UPDATED %s %s=%d score=%d" % (match_id, field, new_value, score)
    return True, [line]


def remove(reg, jrn, pairs):
    """Delete a live match after journalling its complete record."""
    bad = lexer.reject_unknown_keys(pairs, REMOVE_KEYS)
    if bad:
        return _fail(bad)
    if _missing(pairs, REMOVE_KEYS):
        return _fail("MISSING_FIELD")
    if not lexer.valid_id(pairs["match"]):
        return _fail("BAD_ARG")
    match_id = lexer.normalize_id(pairs["match"])
    if not reg.has(match_id):
        return _fail("NOT_FOUND")
    jrn.push(reg.snapshot_of(match_id))
    reg.remove(match_id)
    return True, ["OK REMOVED " + match_id]
