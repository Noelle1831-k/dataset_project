"""Filtering, deterministic ordering and top-K symptom ranking."""
def filter_records(records, symptom, low, high):
    matches = [r for r in records if r.symptom == symptom and low <= r.severity <= high]
    matches.sort(key=lambda r: (-r.severity, r.day, r.rid))
    lines = [f"OK FILTER count={len(matches)}"]
    for r in matches:
        lines.append(f"ITEM id={r.rid} symptom={r.symptom} severity={r.severity} day={r.day}")
    return lines

def leaderboard(records, top_k):
    groups = {}
    for r in records:
        groups.setdefault(r.symptom, []).append(r.severity)
    rows = []
    for symptom, values in groups.items():
        total = 0
        for value in values:
            total += value
        mean_bp = total * 10000 // len(values)
        rows.append((symptom, mean_bp, len(values)))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    chosen = rows[:top_k]
    lines = [f"OK LEADERBOARD count={len(chosen)}"]
    for index, row in enumerate(chosen, 1):
        lines.append(f"RANK rank={index} symptom={row[0]} mean_bp={row[1]} count={row[2]}")
    return lines
