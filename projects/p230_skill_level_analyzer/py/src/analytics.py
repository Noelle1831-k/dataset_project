"""Integer difficulty scoring, tier classification and aggregate statistics."""

TIER_NAMES = ("NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER")


def difficulty(skill):
    """Weight attributes, complexity and progression using basis-point math."""
    weighted = skill.attr * 3 + skill.complexity * 5 + skill.progression * 2
    return weighted // 10


def tier_for(score):
    """Classify a score with inclusive minimum thresholds."""
    if score >= 80:
        return "MASTER"
    elif score >= 60:
        return "EXPERT"
    elif score >= 40:
        return "ADVANCED"
    elif score >= 20:
        return "INTERMEDIATE"
    else:
        return "NOVICE"


def tier_index(score):
    """Return the tier's stable zero-based index for histograms."""
    if score >= 80:
        return 4
    elif score >= 60:
        return 3
    elif score >= 40:
        return 2
    elif score >= 20:
        return 1
    return 0


def statistics(store):
    """Compute totals, integer central values and tier counts."""
    records = store.values()
    count = len(records)
    if count == 0:
        return (0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    scores = []
    total = 0
    minimum = 101
    maximum = 0
    counts = [0, 0, 0, 0, 0]
    for skill in records:
        score = difficulty(skill)
        scores.append(score)
        total += score
        if score < minimum:
            minimum = score
        if score > maximum:
            maximum = score
        counts[tier_index(score)] += 1
    scores.sort()
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    average = total // count
    return (count, average, minimum, maximum, median, counts[0], counts[1], counts[2], counts[3], counts[4])
