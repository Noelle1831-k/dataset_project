"""Integer-only aggregate statistics and deterministic field selection."""

import store


def top_field(store_obj):
    if len(store_obj.profiles) == 0:
        return "none"
    counts = {}
    for profile in store_obj.profiles.values():
        field = profile["field"]
        counts[field] = counts.get(field, 0) + 1
    best = None
    best_count = -1
    for field in sorted(counts.keys()):
        count = counts[field]
        if count > best_count:
            best = field
            best_count = count
    return best


def compute_stats(store_obj):
    users = len(store_obj.profiles)
    pros = 0
    students = 0
    score_total = 0
    cap_total = 0
    for profile in store_obj.profiles.values():
        score_total += profile["score"]
        if profile["role"] == "pro":
            pros += 1
            cap_total += profile["cap"]
        else:
            students += 1
    pending = 0
    accepted = 0
    declined = 0
    for req in store_obj.requests.values():
        if req["status"] == "pending":
            pending += 1
        elif req["status"] == "accepted":
            accepted += 1
        else:
            declined += 1
    unresolved = pending
    resolved = accepted + declined
    if unresolved < 0:
        unresolved = 0
    average = score_total // users if users > 0 else 0
    rate = accepted * 10000 // resolved if resolved > 0 else 0
    fill = accepted * 10000 // cap_total if cap_total > 0 else 0
    return (users, pros, students, len(store_obj.requests), pending,
            accepted, declined, len(store_obj.messages), average,
            top_field(store_obj), rate, fill)


def run_stats(store_obj, args):
    if len(args) != 0:
        return "ERR ARGS"
    values = compute_stats(store_obj)
    return ("STATS users={} pros={} students={} requests={} pending={} "
            "accepted={} declined={} messages={} avg_score={} top_field={} "
            "accept_rate={} fill={}").format(*values)
