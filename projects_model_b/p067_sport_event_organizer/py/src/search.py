"""Predicate filtering, multi-key sorting and top-K selection."""

from domain import event_status


def standings(reg, eid):
    """Sort a roster by points, goal difference, goals for, seed, id."""
    teams = reg.event_teams(eid)
    teams.sort(key=lambda tm: (-tm.points,
                               -(tm.goals_for - tm.goals_against),
                               -tm.goals_for, tm.seed, tm.tid))
    return teams


def top_teams(reg, eid, k):
    """Top-K scoring leaderboard, ties broken by points then seed then id."""
    teams = reg.event_teams(eid)
    teams.sort(key=lambda tm: (-tm.goals_for, -tm.points, tm.seed, tm.tid))
    return teams[:k]


def filter_events(reg, sport, status):
    """Select events by optional sport and derived status, ordered by id."""
    selected = []
    for ev in reg.events:
        teams = len(reg.event_teams(ev.eid))
        state = event_status(teams, ev.capacity, reg.final_count(ev.eid))
        if sport is not None and ev.sport != sport:
            continue
        if status is not None and state != status:
            continue
        selected.append((ev, state))
    selected.sort(key=lambda pair: pair[0].eid)
    return selected
