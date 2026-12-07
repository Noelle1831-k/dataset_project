def efficiency(emp):
    score = 100
    score += emp.skill * 3
    score += emp.perf * 5
    score += emp.completed * 8
    score += emp.trainings * 2
    score -= emp.wage // 100
    return score


def rank_key(emp):
    return (-efficiency(emp), emp.id)


def ranked(state, limit):
    entries = []
    for emp in state["employees"]:
        entries.append((emp, efficiency(emp)))
    entries.sort(key=lambda pair: (-pair[1], pair[0].id))
    if limit < len(entries):
        entries = entries[:limit]
    return entries


def top_one(state):
    entries = ranked(state, 1)
    if len(entries) == 0:
        return None
    return entries[0]


def score_band(score):
    if score >= 700:
        return "ELITE"
    if score >= 450:
        return "STRONG"
    if score >= 250:
        return "STEADY"
    return "DEVELOPING"
