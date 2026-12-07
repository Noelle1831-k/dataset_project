"""Deterministic translation scoring and multi-key top-K ordering."""

def text_score(text):
    words = 0
    letters = 0
    vowels = 0
    digits = 0
    inside = False
    for ch in text:
        if ch == " ":
            inside = False
            continue
        if not inside:
            words += 1
            inside = True
        low = ch.lower()
        if "a" <= low <= "z":
            letters += 1
            if low in "aeiou":
                vowels += 1
        elif "0" <= ch <= "9":
            digits += 1
    value = words * 40 + letters * 2 + vowels * 3 - digits * 8
    return value if value > 0 else 0


def cue_score(cue, lang):
    text = cue.translation(lang)
    if text is None:
        return 0
    return text_score(text)


def rank_cues(cues, lang, limit):
    ordered = sorted(cues, key=lambda c: (-cue_score(c, lang), c.start, c.idx))
    return ordered[:limit]


def best_cue(project, lang):
    best = None
    best_score = -1
    for cue in project.cues:
        score = cue_score(cue, lang)
        if score > best_score:
            best = cue
            best_score = score
        elif score == best_score and best is not None:
            if cue.start < best.start or (cue.start == best.start and cue.idx < best.idx):
                best = cue
    if best is None:
        return None, 0
    return best, best_score
