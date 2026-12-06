"""Aggregate statistics and canonical report formatting."""

import store


def summarize(state):
    living = store.alive_enemies(state)
    threat_total = 0
    hp_total = 0
    max_threat = 0
    for enemy in living:
        threat_total += enemy["threat"]
        hp_total += enemy["hp"]
        if enemy["threat"] > max_threat:
            max_threat = enemy["threat"]
    count = len(living)
    average = 0
    if count > 0:
        average = hp_total // count
    return {
        "alive": count,
        "threat_total": threat_total,
        "avg_hp": average,
        "max_threat": max_threat,
    }


def stats_line(state):
    summary = summarize(state)
    return (
        "STATS level=%d alive=%d defeated=%d threat_total=%d avg_hp=%d "
        "max_threat=%d score=%d energy=%d stealth=%d pos=%d"
        % (
            state["level"],
            summary["alive"],
            state["defeated"],
            summary["threat_total"],
            summary["avg_hp"],
            summary["max_threat"],
            state["score"],
            state["energy"],
            state["stealth"],
            state["position"],
        )
    )


def state_line(state):
    summary = summarize(state)
    return (
        "STATE level=%d tick=%d pos=%d/%d energy=%d/%d stealth=%d score=%d "
        "alive=%d defeated=%d down=%d history=%d"
        % (
            state["level"],
            state["tick"],
            state["position"],
            store.rooms_for(state["level"]),
            state["energy"],
            state["max_energy"],
            state["stealth"],
            state["score"],
            summary["alive"],
            state["defeated"],
            state["down"],
            len(state["history"]),
        )
    )
