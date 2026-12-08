"""Predicate scanning, multi-key ordering and top-K leaderboards."""

from ops import score_party


def resolve_members(repo, party):
    """Map a party's id list onto active character records."""
    members = []
    for cid in party.members:
        ch = repo.find_char(cid)
        if ch is not None:
            members.append(ch)
    return members


def party_entries(repo):
    """Score every active party that still has at least one member."""
    entries = []
    for party in repo.active_parties():
        members = resolve_members(repo, party)
        if not members:
            continue
        entries.append(score_party(repo, party, members))
    return entries


def sort_key(entry):
    """Leaderboard total order: score, harmony, roles descending then pid."""
    return (-entry["score"], -entry["harmony"], -entry["roles"], entry["pid"])


def ranked(entries):
    return sorted(entries, key=sort_key)


def leaderboard(repo, limit):
    """Top-K slice of the ranked party table."""
    return ranked(party_entries(repo))[:limit]


def top_entry(repo):
    """Best party entry or None when no party is scoreable."""
    entries = ranked(party_entries(repo))
    if not entries:
        return None
    return entries[0]
