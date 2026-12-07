"""Deterministic multi-key ranking with stable player-id tie breaks."""


def play_key(play):
    return (-play["total"], play["spend"], play["pid"])


def ordered_plays(challenge):
    plays = [challenge["plays"][pid] for pid in challenge["play_order"]]
    plays.sort(key=play_key)
    return plays


def select_ranked(challenge, limit):
    ordered = ordered_plays(challenge)
    if limit < 1:
        return []
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def rank_lines(challenge, limit):
    shown = select_ranked(challenge, limit)
    lines = ["RANK %s %d" % (challenge["id"], len(shown))]
    for index, play in enumerate(shown, 1):
        lines.append("ENTRY %d %s %d %d %d" % (
            index, play["pid"], play["total"], play["spend"], play["valid"]))
    return lines

