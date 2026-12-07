from ranking import quest_score, grade_for


def collect_scores(store):
    scores = []
    for quest in store.values():
        scores.append(quest_score(quest))
    return scores


def median_of(sorted_scores):
    count = len(sorted_scores)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_scores[middle]
    return (sorted_scores[middle - 1] + sorted_scores[middle]) // 2


def stats_report(store):
    quests = store.values()
    count = len(quests)
    scores = collect_scores(store)
    scores.sort()
    total = sum(scores)
    average = total // count if count > 0 else 0
    median = median_of(scores)
    minimum = scores[0] if count > 0 else 0
    maximum = scores[-1] if count > 0 else 0
    easy = 0
    normal = 0
    hard = 0
    epic = 0
    for quest in quests:
        grade = grade_for(quest_score(quest))
        if grade == "Easy":
            easy += 1
        elif grade == "Normal":
            normal += 1
        elif grade == "Hard":
            hard += 1
        else:
            epic += 1
    return (
        "OK STATS count=%d total=%d avg=%d median=%d min=%d max=%d "
        "easy=%d normal=%d hard=%d epic=%d"
        % (count, total, average, median, minimum, maximum, easy, normal, hard, epic)
    )
