def status(event):
    if event["played"]:
        return "PLAYED"
    if event["total_players"] >= event["capacity"]:
        return "FULL"
    return "OPEN"


def filter_events(state, mode, argument=None):
    selected = []
    for index, event in enumerate(state.events):
        keep = mode == "ALL"
        if mode == "SPORT":
            keep = event["sport"] == argument
        elif mode == "DATE":
            keep = event["date"] == argument
        elif mode == "LOC":
            keep = event["location"] == argument
        if keep:
            selected.append(index)
    return selected


def print_event(event):
    referee = event["referee"]
    if referee == "":
        referee = "-"
    print(
        "EVENT",
        event["id"],
        event["sport"],
        event["date"],
        event["location"],
        event["capacity"],
        len(event["team_ids"]),
        referee,
        status(event),
        str(event["home_score"]) + "-" + str(event["away_score"]),
    )


def print_events(state, indices):
    for index in indices:
        print_event(state.events[index])
