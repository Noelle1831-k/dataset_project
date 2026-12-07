def performance_score(record):
    goals = record["goals"]
    assists = record["assists"]
    minutes = record["minutes"]
    rating = record["rating"]
    bonus = 50 if minutes >= 90 else minutes // 2
    return goals * 300 + assists * 180 + rating * 4 + bonus


def rank_matches(matches, limit):
    decorated = []
    for record in matches:
        score = performance_score(record)
        decorated.append((-score, record["id"], record))
    decorated.sort(key=lambda item: (item[0], item[1]))
    if limit > len(decorated):
        limit = len(decorated)
    ranked = []
    for index in range(limit):
        score = -decorated[index][0]
        ranked.append((decorated[index][2], score))
    return ranked


def best_match(matches):
    best = None
    best_score = 0
    for record in matches:
        score = performance_score(record)
        if best is None or score > best_score:
            best = record
            best_score = score
        elif score == best_score and record["id"] < best["id"]:
            best = record
            best_score = score
    return best, best_score
