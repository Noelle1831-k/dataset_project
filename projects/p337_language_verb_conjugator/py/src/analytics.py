"""Aggregate statistics and fixed-format report lines."""

from parser import LANGS, GROUPS


def collected(store, lang):
    """Verbs contributing to the report: all, or a single language."""
    if lang == "*":
        return store.all_verbs()
    return [verb for verb in store.all_verbs() if verb.lang == lang]


def count_langs(verbs):
    seen = []
    for verb in verbs:
        if verb.lang not in seen:
            seen.append(verb.lang)
    return len(seen)


def count_groups(verbs):
    tally = [0] * len(GROUPS)
    for verb in verbs:
        idx = 0
        while idx < len(GROUPS):
            if GROUPS[idx] == verb.group:
                tally[idx] += 1
                break
            idx += 1
    return tally


def count_overrides(verbs):
    total = 0
    for verb in verbs:
        for cell in verb.ovr:
            if cell != "":
                total += 1
    return total


def length_summary(verbs):
    """Integer mean, min, max and lower median of infinitive lengths."""
    if not verbs:
        return 0, 0, 0, 0
    lengths = sorted([len(verb.inf) for verb in verbs])
    total = sum(lengths)
    mean = total // len(lengths)
    low = lengths[0]
    high = lengths[-1]
    median = lengths[(len(lengths) - 1) // 2]
    return mean, low, high, median


def render(store, lang):
    """Emit the five STATS lines as a list of finished strings."""
    verbs = collected(store, lang)
    tally = count_groups(verbs)
    mean, low, high, median = length_summary(verbs)
    lines = []
    lines.append("VERBS %d" % len(verbs))
    lines.append("LANGS %d" % count_langs(verbs))
    lines.append("GROUPS %d %d %d %d" % (tally[0], tally[1], tally[2], tally[3]))
    lines.append("FORMS %d" % count_overrides(verbs))
    lines.append("LEN %d %d %d %d" % (mean, low, high, median))
    return lines
