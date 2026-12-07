"""Predicate scanning and deterministic top-K party ranking."""

from metrics import score_components


def is_rankable(party, registry):
    """A party is rankable only while all referenced heroes exist."""
    return all(member in registry.heroes for member in party.members)


def scan_parties(parties, registry):
    """Build score rows for every currently valid formation."""
    rows = []
    for party in parties.values():
        if not is_rankable(party, registry):
            continue
        heroes = [registry.heroes[member] for member in party.members]
        components = score_components(heroes)
        rows.append({
            "party_id": party.party_id,
            "score": components["score"],
            "formed_step": party.formed_step,
            "size": len(heroes),
        })
    return rows


def rank_parties(parties, registry, limit):
    """Sort by score, earlier formation, then lexical id; return top K."""
    rows = scan_parties(parties, registry)
    rows.sort(key=lambda row: (-row["score"], row["formed_step"],
                               row["party_id"]))
    selected = rows[:limit]
    ranked = []
    for index, row in enumerate(selected, 1):
        ranked.append({
            "rank": index,
            "party_id": row["party_id"],
            "score": row["score"],
        })
    return ranked
