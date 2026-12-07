"""Bounded snapshot stack backing the UNDO command."""

import store


def snapshot(garage):
    row = {"track": garage["track"], "laps": garage["laps"], "drivers": []}
    for drv in garage["drivers"]:
        copy = {}
        for key in drv:
            copy[key] = drv[key]
        row["drivers"].append(copy)
    return row


def push(garage):
    # History is bounded; the oldest snapshot falls off once the cap is reached.
    garage["snapshots"].append(snapshot(garage))
    while len(garage["snapshots"]) > store.MAX_SNAPSHOTS:
        garage["snapshots"].pop(0)


def undo(garage):
    if len(garage["snapshots"]) == 0:
        return "ERR EMPTY_HISTORY"
    row = garage["snapshots"].pop()
    garage["track"] = row["track"]
    garage["laps"] = row["laps"]
    garage["drivers"] = row["drivers"]
    return "OK UNDO"


def depth(garage):
    return len(garage["snapshots"])
