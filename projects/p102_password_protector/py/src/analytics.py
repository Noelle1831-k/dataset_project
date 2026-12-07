"""Integer-only aggregate statistics and report formatting."""


def median_score(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def stats_report(vault):
    entries = vault.all_entries()
    if not entries:
        return "STATS 0 0 0 0 0 0 0 0"
    scores = [entry.score for entry in entries]
    total = len(scores)
    score_sum = sum(scores)
    average = score_sum // total
    maximum = max(scores)
    minimum = min(scores)
    weak = sum(1 for score in scores if score < 50)
    secret_counts = {}
    for entry in entries:
        secret_counts[entry.fingerprint] = secret_counts.get(entry.fingerprint, 0) + 1
    reused = 0
    for entry in entries:
        if secret_counts[entry.fingerprint] > 1:
            reused += 1
    unique = len(secret_counts)
    median = median_score(scores)
    return f"STATS {total} {average} {median} {maximum} {minimum} {weak} {reused} {unique}"
