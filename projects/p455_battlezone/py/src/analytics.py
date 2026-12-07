"""Aggregate arena statistics and integer-safe report formatting."""

from parser import expect_args
import store


def pick_top_team(state):
    """Choose by cumulative kills, then damage, and otherwise no winner."""
    kills_a = state["team_kills"]["A"]
    kills_b = state["team_kills"]["B"]
    if kills_a > kills_b:
        return "A"
    if kills_b > kills_a:
        return "B"
    damage_a = state["team_damage"]["A"]
    damage_b = state["team_damage"]["B"]
    if damage_a > damage_b:
        return "A"
    if damage_b > damage_a:
        return "B"
    return "NONE"


def arena_stats(state, args):
    """Summarize population, cumulative combat and floor average health."""
    expect_args(args, 0)
    store.require_ready(state)
    tanks = len(state["tanks"])
    avg_hp = 0
    if tanks > 0:
        avg_hp = store.team_hp_total(state) // tanks
    total_kills = state["team_kills"]["A"] + state["team_kills"]["B"]
    total_damage = state["team_damage"]["A"] + state["team_damage"]["B"]
    team_a = "{}/{}/{}".format(
        store.team_alive(state, "A"), state["team_kills"]["A"],
        state["team_damage"]["A"])
    team_b = "{}/{}/{}".format(
        store.team_alive(state, "B"), state["team_kills"]["B"],
        state["team_damage"]["B"])
    return ("STATS tanks={} destroyed={} powerups={} total_kills={} "
            "total_damage={} avg_hp={} top_team={} A={} B={}").format(
                tanks, state["destroyed"], len(state["powers"]), total_kills,
                total_damage, avg_hp, pick_top_team(state), team_a, team_b)
