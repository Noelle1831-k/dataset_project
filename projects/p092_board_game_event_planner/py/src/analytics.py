"""Aggregate counters and integer report formatting."""
import history
from store import party_of, find_player
from query import top_event

TIER_ORDER = ("NOVICE", "CASUAL", "REGULAR", "VETERAN", "EXPERT")


def tier_spread(state, eid):
    """Per-tier attendee counts joined into one compact token."""
    rows = party_of(state, eid)
    bucket = [0, 0, 0, 0, 0]
    for row in rows:
        tier = find_player(state, row["pid"])["tier"]
        bucket[tier - 1] += 1
    parts = []
    for idx in range(len(bucket)):
        parts.append("%s:%d" % (TIER_ORDER[idx], bucket[idx]))
    return ",".join(parts)


def cmd_stats(state, hist):
    attendees = len(state.attendees)
    events = len(state.events)
    mean = 0
    if events > 0:
        mean = attendees * 1000 // events
    best_id, best_count = top_event(state)
    games = len(state.games)
    lines = [
        "STATS events=%d players=%d games=%d sessions=%d attendees=%d" % (
            events, len(state.players), games, len(state.sessions), attendees),
        "MEAN party_milli=%d top_event=%s top_count=%d undo_depth=%d" % (
            mean, best_id, best_count, history.depth(hist)),
        "TIERS " + (tier_spread(state, best_id) if best_id != "-" else "-"),
    ]
    return True, lines
