"""Deterministic multi-key risk ranking with explicit tie-breaking."""

import parser

SEV_WEIGHT = 100
TIER_WEIGHT = 40
ALERT_WEIGHT = 25
OFFLINE_PENALTY = 60


def risk_score(cam):
    """Integer-only composite risk score for one camera."""
    score = cam.sev_sum * SEV_WEIGHT
    score += (6 - cam.tier) * TIER_WEIGHT
    score += cam.alerts * ALERT_WEIGHT
    if cam.active == 0:
        score += OFFLINE_PENALTY
    return score


def rank_key(cam):
    """Sort ascending on this tuple == descending on the composite score."""
    return (-risk_score(cam), -cam.sev_sum, cam.tier, cam.cid)


def do_rank(state, tokens):
    if len(tokens) != 2 and len(tokens) != 3:
        return ["ERR ARG_COUNT"]
    code, limit = parser.parse_bounded(tokens[1], 0, 1000)
    if code is not None:
        return [code]
    zone = None
    if len(tokens) == 3:
        if not parser.is_valid_id(tokens[2]):
            return ["ERR BAD_ID"]
        zone = tokens[2]
    pool = []
    for key in state.cams:
        cam = state.cams[key]
        if zone is not None and cam.zone != zone:
            continue
        pool.append(cam)
    pool.sort(key=rank_key)
    lines = []
    pos = 0
    while pos < len(pool) and pos < limit:
        cam = pool[pos]
        lines.append("RANK %d %s %d" % (pos + 1, cam.cid, risk_score(cam)))
        pos += 1
    if not lines:
        return ["NONE"]
    return lines
