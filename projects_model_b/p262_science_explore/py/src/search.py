"""Predicate filtering, range scans and multi-key leaderboard ordering."""
from metrics import score_session

RANK_LIMIT = 20


def scan_key(session):
    """SCAN sort key: score desc, median desc, sid asc."""
    return (-score_session(session), -session.median(), session.sid)


def rank_key(session):
    """RANK sort key: score desc, calibration desc, sid asc."""
    return (-score_session(session), -session.calibration, session.sid)


def filter_sessions(registry, domain, low, high):
    """Select sessions of one domain whose score falls in the closed window."""
    rows = []
    for session in registry.sessions():
        if session.domain != domain:
            continue
        score = score_session(session)
        if score < low or score > high:
            continue
        rows.append(session)
    rows.sort(key=scan_key)
    return rows


def leaderboard(registry, limit):
    """Top-K sessions over the whole registry with deterministic tie-breaks."""
    if limit < 1:
        return []
    if limit > RANK_LIMIT:
        limit = RANK_LIMIT
    rows = registry.sessions()
    rows.sort(key=rank_key)
    if len(rows) > limit:
        rows = rows[:limit]
    return rows


def best_session(registry, domain=None):
    """Highest scoring session, optionally restricted to one domain."""
    rows = []
    for session in registry.sessions():
        if domain is not None and session.domain != domain:
            continue
        rows.append(session)
    if not rows:
        return None
    rows.sort(key=rank_key)
    return rows[0]


def domain_census(registry):
    """Count sessions per domain for the STATS census line."""
    return registry.counts_by_domain()
