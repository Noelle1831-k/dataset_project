from analytics import score_event
from store import all_hits


def rank_key(state, hit):
    return (-score_event(state, hit), -hit["vel"], hit["step"], hit["id"])


def rank_all(state):
    entries = []
    for hit in all_hits(state):
        entries.append((score_event(state, hit), dict(hit)))
    entries.sort(key=lambda entry: (-entry[0], -entry[1]["vel"],
                                    entry[1]["step"], entry[1]["id"]))
    return entries


def top_ranked(state, limit):
    entries = rank_all(state)
    if limit > len(entries):
        limit = len(entries)
    ranked = []
    for index in range(limit):
        score, hit = entries[index]
        ranked.append({"rank": index + 1, "id": hit["id"], "score": score})
    return ranked
