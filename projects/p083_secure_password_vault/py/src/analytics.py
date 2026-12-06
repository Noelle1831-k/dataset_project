"""Deterministic strength scoring, grade lookup and aggregate reports."""

import parser


def score_password(password):
    n = len(password)
    if n == 0:
        return 0
    flags = [False, False, False, False]
    seen = set()
    classes = 0
    repeats = 0
    previous = ""
    for ch in password:
        cid = parser.char_class(ch)
        if not flags[cid]:
            flags[cid] = True
            classes += 1
        if ch not in seen:
            seen.add(ch)
        if ch == previous:
            repeats += 1
        previous = ch
    unique = len(seen)
    base = min(n, 20) * 3
    bonus = classes * 6
    variety = min(unique, 8)
    penalty = min(repeats, 8)
    score = base + bonus + variety - penalty
    if score < 0:
        return 0
    if score > 100:
        return 100
    return score


def grade_of(score):
    if score >= 85:
        return "A"
    if score >= 70:
        return "B"
    if score >= 50:
        return "C"
    if score >= 30:
        return "D"
    return "F"


def stats_line(st, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    name = tokens[1]
    if not parser.valid_vault_name(name):
        return ["ERR NAME"]
    vault = st.find_vault(name)
    if vault is None:
        return ["ERR NOVAULT"]
    entries = st.vault_entries(name)
    count = len(entries)
    grades = {"A": 0, "B": 0, "C": 0, "D": 0, "F": 0}
    scores = []
    for entry in entries:
        scores.append(entry.score)
        if entry.grade in grades:
            grades[entry.grade] += 1
    scores.sort()
    if count == 0:
        avg = 0
        median = 0
        minimum = 0
        maximum = 0
        weak = 0
    else:
        total = sum(scores)
        avg = total // count
        median = scores[(count - 1) // 2]
        minimum = scores[0]
        maximum = scores[-1]
        weak = 0
        for value in scores:
            if value < 50:
                weak += 1
    parts = [str(x) for x in (count, avg, median, minimum, maximum, weak)]
    for key in ("A", "B", "C", "D", "F"):
        parts.append(str(grades[key]))
    return ["STATS " + name + " " + " ".join(parts)]
