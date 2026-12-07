"""Statistical rollups and canonical output formatters."""

import search
from domain import FIX_FINAL, event_status


def mean_bp(total, count):
    """Integer basis-point mean; zero when there is no sample."""
    if count == 0:
        return 0
    return (total * 10000) // count


def lower_median(values):
    """Lower median of an already sorted list."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def event_line(reg, ev):
    """One-line event summary with derived counters."""
    roster = reg.event_teams(ev.eid)
    crew = reg.event_refs(ev.eid)
    fixtures = reg.event_fixtures(ev.eid)
    finals = sum(1 for fx in fixtures if fx.status == FIX_FINAL)
    status = event_status(len(roster), ev.capacity, finals)
    return ("OK REPORT kind=event id=%s sport=%s capacity=%d fee=%d "
            "teams=%d refs=%d fixtures=%d final=%d goals=%d status=%s"
            % (ev.eid, ev.sport, ev.capacity, ev.fee, len(roster), len(crew),
               len(fixtures), finals, reg.event_goals(ev.eid), status))


def stats_line(reg):
    """Global integer rollups over every final fixture."""
    totals = sorted(fx.home_score + fx.away_score for fx in reg.fixtures
                    if fx.status == FIX_FINAL)
    goals = sum(totals)
    count = len(totals)
    return ("OK REPORT kind=stats events=%d teams=%d refs=%d fixtures=%d "
            "final=%d goals=%d mean_bp=%d median=%d max=%d min=%d"
            % (len(reg.events), len(reg.teams), len(reg.refs),
               len(reg.fixtures), count, goals, mean_bp(goals, count),
               lower_median(totals), totals[-1] if count else 0,
               totals[0] if count else 0))


def table_lines(reg, ev):
    """Header plus one ROW line per team in standings order."""
    rows = search.standings(reg, ev.eid)
    lines = ["OK REPORT kind=table event=%s rows=%d" % (ev.eid, len(rows))]
    for pos, tm in enumerate(rows, 1):
        diff = tm.goals_for - tm.goals_against
        lines.append("ROW pos=%d team=%s seed=%d played=%d w=%d d=%d l=%d "
                     "gf=%d ga=%d gd=%d points=%d"
                     % (pos, tm.tid, tm.seed, tm.played, tm.wins, tm.draws,
                        tm.losses, tm.goals_for, tm.goals_against, diff,
                        tm.points))
    return lines


def filter_lines(reg, sport, status):
    """Header plus one EV line per matching event."""
    selected = search.filter_events(reg, sport, status)
    lines = ["OK REPORT kind=filter n=%d" % len(selected)]
    for ev, state in selected:
        lines.append("EV id=%s sport=%s status=%s teams=%d fixtures=%d"
                     % (ev.eid, ev.sport, state, len(reg.event_teams(ev.eid)),
                        len(reg.event_fixtures(ev.eid))))
    return lines


def top_lines(reg, ev, k):
    """Header plus one RANK line per leading scorer, capped at k."""
    rows = search.top_teams(reg, ev.eid, k)
    lines = ["OK REPORT kind=top event=%s n=%d" % (ev.eid, len(rows))]
    for rank, tm in enumerate(rows, 1):
        lines.append("RANK r=%d team=%s goals=%d points=%d"
                     % (rank, tm.tid, tm.goals_for, tm.points))
    return lines
