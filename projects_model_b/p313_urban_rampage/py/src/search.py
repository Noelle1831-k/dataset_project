"""Predicate filtering, deterministic ordering and top-K leaderboards."""


def passes(vig, min_score, max_heat):
    """Predicate combining the score floor and heat ceiling filters."""
    if vig.score < min_score:
        return False
    if vig.heat > max_heat:
        return False
    return True


def filter_roster(roster, min_score, max_heat):
    """Keep vigilantes satisfying both inclusive bounds."""
    picked = []
    for vig in roster:
        if passes(vig, min_score, max_heat):
            picked.append(vig)
    return picked


def rank_key(vig):
    """Five-part descending key with ascending identifier tie-break."""
    return (-vig.score, -vig.captures, -vig.skill, -vig.stealth, vig.vid)


def order_roster(roster):
    """Sort a copy without mutating the registry insertion order."""
    return sorted(roster, key=rank_key)


def take_top(roster, k):
    """Return at most k entries after deterministic ordering."""
    ordered = order_roster(roster)
    return ordered[:k]


def top_k(roster, k, min_score, max_heat):
    """Filter, order and truncate in one pipeline."""
    return take_top(filter_roster(roster, min_score, max_heat), k)


def count_matches(roster, min_score, max_heat):
    """Number of roster entries meeting the current bounds."""
    matches = 0
    for vig in roster:
        if passes(vig, min_score, max_heat):
            matches += 1
    return matches


def render_ranked(roster, k, min_score, max_heat):
    """Render leaderboard header plus one canonical line per rank."""
    picked = top_k(roster, k, min_score, max_heat)
    lines = ["OK LEADERBOARD count=%d" % len(picked)]
    index = 1
    for vig in picked:
        lines.append("RANK i=%d id=%s score=%d captures=%d heat=%d"
                     % (index, vig.vid, vig.score, vig.captures, vig.heat))
        index += 1
    return lines
