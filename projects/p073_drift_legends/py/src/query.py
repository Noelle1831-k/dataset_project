"""Read-only projections: session rendering and archived-run filtering."""


def format_state(session, track):
    if session is None:
        return "STATE none"
    corners = len(track["corners"])
    return (
        "STATE car=%s track=%s corner=%d/%d score=%d combo=%d max=%d fuel=%d/%d drifts=%d"
        % (
            session["car"],
            session["track"],
            session["corner_index"],
            corners,
            session["score"],
            session["combo"],
            session["max_combo"],
            session["fuel"],
            session["fuel_cap"],
            session["drifts"],
        )
    )


def filter_runs(runs, car_id):
    if car_id is None:
        return list(runs)
    selected = []
    for run in runs:
        if run["car"] == car_id:
            selected.append(run)
    return selected


def collect_ids(items, key):
    seen = []
    for item in items:
        value = item[key]
        if value not in seen:
            seen.append(value)
    return seen


def total_score(runs):
    total = 0
    for run in runs:
        total += run["score"]
    return total
