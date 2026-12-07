def evaluate(record):
    penalty = 0
    issues = 0
    if record.indent != 2 and record.indent != 4:
        penalty += 12
        issues += 1
    if record.docs < 10:
        penalty += 18
        issues += 1
    if record.depth > 4:
        penalty += min(24, (record.depth - 4) * 6)
        issues += 1
    if record.unused > 0:
        penalty += min(24, record.unused * 4)
        issues += 1
    score = 100 - penalty
    if score < 0:
        score = 0
    if score >= 90:
        grade = "A"
    elif score >= 75:
        grade = "B"
    elif score >= 60:
        grade = "C"
    else:
        grade = "D"
    return score, grade, issues


def statistics(store, lang_filter, selector):
    rows = selector(store, lang_filter)
    if not rows:
        return "STATS 0 0 0 0 0 0"
    scores = []
    total = 0
    flagged = 0
    for record in rows:
        score, grade, issues = evaluate(record)
        scores.append(score)
        total += score
        if issues > 0:
            flagged += 1
    scores.sort()
    count = len(scores)
    average = total // count
    median = scores[(count - 1) // 2]
    minimum = scores[0]
    maximum = scores[count - 1]
    return f"STATS {count} {average} {median} {minimum} {maximum} {flagged}"
