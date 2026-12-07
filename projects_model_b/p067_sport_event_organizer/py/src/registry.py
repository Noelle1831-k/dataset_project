"""Indexed in-memory repository with snapshot/restore support."""

from domain import Event, Fixture, Referee, Team, FIX_FINAL


class Registry:
    """Ordered collections with small linear lookups (bounded domain sizes)."""

    def __init__(self):
        self.events = []
        self.teams = []
        self.refs = []
        self.fixtures = []

    def event(self, eid):
        for ev in self.events:
            if ev.eid == eid:
                return ev
        return None

    def team(self, eid, tid):
        for tm in self.teams:
            if tm.event == eid and tm.tid == tid:
                return tm
        return None

    def ref(self, eid, rid):
        for rf in self.refs:
            if rf.event == eid and rf.rid == rid:
                return rf
        return None

    def fixture(self, fid):
        for fx in self.fixtures:
            if fx.fid == fid:
                return fx
        return None

    def event_teams(self, eid):
        return [tm for tm in self.teams if tm.event == eid]

    def event_refs(self, eid):
        return [rf for rf in self.refs if rf.event == eid]

    def event_fixtures(self, eid):
        return [fx for fx in self.fixtures if fx.event == eid]

    def final_count(self, eid):
        return sum(1 for fx in self.fixtures if fx.event == eid and fx.status == FIX_FINAL)

    def event_goals(self, eid):
        total = 0
        for fx in self.fixtures:
            if fx.event == eid and fx.status == FIX_FINAL:
                total += fx.home_score + fx.away_score
        return total

    def snapshot(self):
        """Freeze the whole repository into plain primitive rows."""
        return {
            "events": [[e.eid, e.sport, e.capacity, e.fee] for e in self.events],
            "teams": [[t.event, t.tid, t.seed, t.points, t.played, t.wins,
                       t.draws, t.losses, t.goals_for, t.goals_against]
                      for t in self.teams],
            "refs": [[r.event, r.rid, r.grade] for r in self.refs],
            "fixtures": [[f.event, f.fid, f.home, f.away, f.ref, f.slot,
                          f.status, f.home_score, f.away_score]
                         for f in self.fixtures],
        }

    def restore(self, snap):
        """Rebuild entities from a snapshot produced by snapshot()."""
        self.events = [Event(*row) for row in snap["events"]]
        self.teams = [Team(*row) for row in snap["teams"]]
        self.refs = [Referee(*row) for row in snap["refs"]]
        self.fixtures = [Fixture(*row) for row in snap["fixtures"]]
