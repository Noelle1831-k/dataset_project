"""Conjugation derivation, difficulty scoring and deterministic top-K ranking."""

from parser import TENSES, PERSONS, find_index

ENDINGS = {
    "ar": {
        "pres": ("o", "as", "a", "amos", "ais", "an"),
        "pret": ("e", "aste", "o", "amos", "asteis", "aron"),
        "fut": ("e", "as", "a", "emos", "eis", "an"),
        "impf": ("aba", "abas", "aba", "abamos", "abais", "aban"),
        "subj": ("e", "es", "e", "emos", "eis", "en"),
    },
    "er": {
        "pres": ("o", "es", "e", "emos", "eis", "en"),
        "pret": ("i", "iste", "io", "imos", "isteis", "ieron"),
        "fut": ("e", "as", "a", "emos", "eis", "an"),
        "impf": ("ia", "ias", "ia", "iamos", "iais", "ian"),
        "subj": ("a", "as", "a", "amos", "ais", "an"),
    },
    "ir": {
        "pres": ("o", "es", "e", "imos", "is", "en"),
        "pret": ("i", "iste", "io", "imos", "isteis", "ieron"),
        "fut": ("e", "as", "a", "emos", "eis", "an"),
        "impf": ("ia", "ias", "ia", "iamos", "iais", "ian"),
        "subj": ("a", "as", "a", "amos", "ais", "an"),
    },
    "irr": {
        "pres": ("o", "es", "e", "imos", "is", "en"),
        "pret": ("i", "iste", "o", "imos", "isteis", "ieron"),
        "fut": ("e", "as", "a", "emos", "eis", "an"),
        "impf": ("ia", "ias", "ia", "iamos", "iais", "ian"),
        "subj": ("a", "as", "a", "amos", "ais", "an"),
    },
}

GROUP_WEIGHT = {"ar": 1, "er": 2, "ir": 3, "irr": 5}
TENSE_WEIGHT = {"pres": 1, "pret": 2, "fut": 3, "impf": 4, "subj": 5}


def prefix_overlap(form, inf):
    """Length of the shared leading run of two lowercase strings."""
    limit = len(form)
    if len(inf) < limit:
        limit = len(inf)
    idx = 0
    while idx < limit:
        if form[idx] != inf[idx]:
            break
        idx += 1
    return idx


def conjugate(verb, tense, person):
    """Derived or overridden surface form; None for unknown tense/person."""
    ti = find_index(tense, TENSES)
    pi = find_index(person, PERSONS)
    if ti < 0 or pi < 0:
        return None
    slot = ti * 6 + pi
    if verb.ovr[slot] != "":
        return verb.ovr[slot]
    base = verb.inf if tense == "fut" else verb.stem
    tail = ENDINGS[verb.group][tense][pi]
    return base + tail


def difficulty(verb, tense, person):
    """Integer-only difficulty score combining length, overlap and weights."""
    form = conjugate(verb, tense, person)
    if form is None:
        return -1
    ti = find_index(tense, TENSES)
    pi = find_index(person, PERSONS)
    score = 10 * len(form) + 3 * prefix_overlap(form, verb.inf)
    score += GROUP_WEIGHT[verb.group] + 5 * TENSE_WEIGHT[tense]
    if verb.ovr[ti * 6 + pi] != "":
        score += 7
    return score


def rank_verbs(store, tense, person, k):
    """Difficulty ranking: score desc, then form asc, then id asc."""
    rows = []
    for verb in store.all_verbs():
        form = conjugate(verb, tense, person)
        if form is None:
            continue
        rows.append((-difficulty(verb, tense, person), form, verb.vid))
    rows.sort()
    trimmed = rows[:k]
    return [(vid, -neg, form) for neg, form, vid in trimmed]
