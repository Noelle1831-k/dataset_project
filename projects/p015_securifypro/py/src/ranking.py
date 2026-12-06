from parser import CATEGORY_WEIGHTS


def risk_score(record, occurrences):
    base = record["severity"] * CATEGORY_WEIGHTS[record["category"]]
    repeat = occurrences.get(record["source"], 0) * 7
    residue = record["id"] % 5
    return base + repeat + residue


def ranked_records(records, occurrences, limit):
    decorated = []
    for record in records:
        score = risk_score(record, occurrences)
        decorated.append((record, score))
    decorated.sort(key=lambda pair: (-pair[1], -pair[0]["severity"], pair[0]["id"]))
    if limit is not None:
        decorated = decorated[:limit]
    return decorated


def plan_response(records, occurrences, capacity):
    items = sorted(records, key=lambda item: item["id"])
    count = len(items)
    dp = [0] * (capacity + 1)
    take = [[False] * (capacity + 1) for _ in range(count)]
    for index in range(count):
        record = items[index]
        cost = (record["severity"] + 9) // 10
        value = risk_score(record, occurrences)
        current = capacity
        while current >= cost:
            candidate = dp[current - cost] + value
            if candidate > dp[current]:
                dp[current] = candidate
                take[index][current] = True
            current -= 1
    chosen = []
    cursor = capacity
    index = count - 1
    while index >= 0:
        if take[index][cursor]:
            chosen.append(items[index]["id"])
            cursor -= (items[index]["severity"] + 9) // 10
        index -= 1
    chosen.sort()
    cost_used = 0
    for record_id in chosen:
        for record in items:
            if record["id"] == record_id:
                cost_used += (record["severity"] + 9) // 10
                break
    return dp[capacity], cost_used, chosen
