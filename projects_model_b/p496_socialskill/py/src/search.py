"""Predicate ordering, leaderboard selection, and peer compatibility search."""

import domain
from lexer import ProtocolError


def leaderboard(registry, skill, limit):
    """Rank members by one skill, breaking equal scores by ascending id."""
    if registry.count() == 0:
        raise ProtocolError("EMPTY")
    users = sorted(registry.all_users(), key=lambda u: (-u.points[skill], u.uid))
    lines = []
    for index, user in enumerate(users[:limit], 1):
        lines.append("RANK %d %s %d" % (index, user.uid, user.points[skill]))
    return lines


def compatibility(left, right):
    """Sum per-skill similarity, each lane contributing at most 10000."""
    score = 0
    for skill in domain.SKILLS:
        a = domain.skill_pct(left.points[skill], left.goals[skill])
        b = domain.skill_pct(right.points[skill], right.goals[skill])
        score += domain.BASIS - abs(a - b)
    return score


def match_peer(registry, uid):
    """Find the most complementary peer with a deterministic id tie-break."""
    user = registry.get(uid)
    peers = [u for u in registry.all_users() if u.uid != uid]
    if not peers:
        raise ProtocolError("EMPTY")
    best = peers[0]
    best_score = compatibility(user, best)
    for peer in peers[1:]:
        score = compatibility(user, peer)
        if score > best_score or (score == best_score and peer.uid < best.uid):
            best, best_score = peer, score
    return ["MATCH %s score=%d peer_focus=%s" % (best.uid, best_score, best.focus)]
