def score_total(event):
    return event["home_score"] + event["away_score"]


def sort_indices(state, indices):
    def schedule_key(index):
        event = state.events[index]
        return (event["date"], event["id"])

    return sorted(indices, key=schedule_key)


def top_played(state):
    best_id = 0
    best_score = -1
    for event in state.events:
        if not event["played"]:
            continue
        total = score_total(event)
        if total > best_score:
            best_score = total
            best_id = event["id"]
        elif total == best_score and (best_id == 0 or event["id"] < best_id):
            best_id = event["id"]
    return best_id
