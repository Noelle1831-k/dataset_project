"""Stateful command handlers and policy rules for the organiser engine."""

import metrics
from domain import (FIX_FINAL, FIX_SCHED, MAX_EVENTS, MAX_FIXTURES,
                    MAX_REFS, MAX_SCORE, MAX_SEED, MAX_SLOT, RESULT_AWAY,
                    RESULT_DRAW, RESULT_HOME, SPORT_CODES, STATUSES,
                    Event, Fixture, Referee, Team, event_status, score_result,
                    seed_allowed)
from lexer import decode_enum, decode_id, decode_int, keys_ok

MUTATING = ("EVENT", "TEAM", "REF", "FIXTURE", "PLAY")
EVENT_KEYS = ("id", "sport", "capacity", "fee")
TEAM_KEYS = ("event", "team", "seed")
REF_KEYS = ("event", "ref", "grade")
FIX_KEYS = ("event", "fixture", "home", "away", "ref", "slot")
PLAY_KEYS = ("fixture", "home_score", "away_score")
ROLL_KEYS = ("n",)
REPORT_KEYS = ("kind", "event", "sport", "status", "k")
REPORT_KINDS = ("EVENT", "TABLE", "STATS", "FILTER", "TOP")


class OperationEngine:
    """Routes parsed commands onto the registry and the undo journal."""

    def __init__(self, registry, journal):
        self.reg = registry
        self.journal = journal
        self.handlers = {
            "EVENT": self.do_event,
            "TEAM": self.do_team,
            "REF": self.do_ref,
            "FIXTURE": self.do_fixture,
            "PLAY": self.do_play,
            "ROLLBACK": self.do_rollback,
            "REPORT": self.do_report,
        }

    def execute(self, command, pairs):
        """Run one command, returning the exact output lines."""
        if command is None or pairs is None:
            return ["ERR SYNTAX"]
        handler = self.handlers.get(command)
        if handler is None:
            return ["ERR SYNTAX"]
        snapshot = self.reg.snapshot() if command in MUTATING else None
        code, lines = handler(pairs)
        if code:
            return ["ERR " + code]
        if snapshot is not None:
            self.journal.push(snapshot)
        return lines

    def do_event(self, pairs):
        if not keys_ok(pairs, EVENT_KEYS, EVENT_KEYS):
            return "ARG", []
        eid = decode_id(pairs["id"])
        sport = decode_enum(pairs["sport"], SPORT_CODES)
        capacity = decode_int(pairs["capacity"], 1, MAX_SEED)
        fee = decode_int(pairs["fee"], 0, 100000)
        if eid is None or sport is None or capacity is None or fee is None:
            return "ARG", []
        if len(self.reg.events) >= MAX_EVENTS:
            return "LIMIT", []
        if self.reg.event(eid) is not None:
            return "DUP", []
        self.reg.events.append(Event(eid, sport, capacity, fee))
        status = event_status(0, capacity, 0)
        return "", ["OK EVENT id=%s sport=%s capacity=%d fee=%d status=%s"
                    % (eid, sport, capacity, fee, status)]

    def do_team(self, pairs):
        if not keys_ok(pairs, TEAM_KEYS, TEAM_KEYS):
            return "ARG", []
        eid = decode_id(pairs["event"])
        tid = decode_id(pairs["team"])
        seed = decode_int(pairs["seed"], 1, MAX_SEED)
        if eid is None or tid is None or seed is None:
            return "ARG", []
        ev = self.reg.event(eid)
        if ev is None:
            return "NOTFOUND", []
        roster = self.reg.event_teams(eid)
        if len(roster) >= ev.capacity:
            return "LIMIT", []
        if not seed_allowed(seed, ev.capacity):
            return "ARG", []
        if self.reg.team(eid, tid) is not None:
            return "DUP", []
        if any(tm.seed == seed for tm in roster):
            return "DUP", []
        self.reg.teams.append(Team(eid, tid, seed))
        count = len(roster) + 1
        status = event_status(count, ev.capacity, self.reg.final_count(eid))
        return "", ["OK TEAM event=%s team=%s seed=%d count=%d status=%s"
                    % (eid, tid, seed, count, status)]

    def do_ref(self, pairs):
        if not keys_ok(pairs, REF_KEYS, REF_KEYS):
            return "ARG", []
        eid = decode_id(pairs["event"])
        rid = decode_id(pairs["ref"])
        grade = decode_int(pairs["grade"], 1, 5)
        if eid is None or rid is None or grade is None:
            return "ARG", []
        if self.reg.event(eid) is None:
            return "NOTFOUND", []
        crew = self.reg.event_refs(eid)
        if len(crew) >= MAX_REFS:
            return "LIMIT", []
        if self.reg.ref(eid, rid) is not None:
            return "DUP", []
        self.reg.refs.append(Referee(eid, rid, grade))
        return "", ["OK REF event=%s ref=%s grade=%d refs=%d"
                    % (eid, rid, grade, len(crew) + 1)]

    def do_fixture(self, pairs):
        if not keys_ok(pairs, FIX_KEYS, FIX_KEYS):
            return "ARG", []
        eid = decode_id(pairs["event"])
        fid = decode_id(pairs["fixture"])
        home = decode_id(pairs["home"])
        away = decode_id(pairs["away"])
        rid = decode_id(pairs["ref"])
        slot = decode_int(pairs["slot"], 1, MAX_SLOT)
        if None in (eid, fid, home, away, rid, slot):
            return "ARG", []
        if self.reg.event(eid) is None:
            return "NOTFOUND", []
        if self.reg.team(eid, home) is None:
            return "NOTFOUND", []
        if self.reg.team(eid, away) is None:
            return "NOTFOUND", []
        if home == away:
            return "ARG", []
        if self.reg.ref(eid, rid) is None:
            return "NOTFOUND", []
        fixtures = self.reg.event_fixtures(eid)
        if len(fixtures) >= MAX_FIXTURES:
            return "LIMIT", []
        if self.reg.fixture(fid) is not None:
            return "DUP", []
        if any(fx.slot == slot for fx in fixtures):
            return "DUP", []
        self.reg.fixtures.append(Fixture(eid, fid, home, away, rid, slot))
        return "", ["OK FIXTURE event=%s fixture=%s home=%s away=%s ref=%s slot=%d fixtures=%d"
                    % (eid, fid, home, away, rid, slot, len(fixtures) + 1)]

    def do_play(self, pairs):
        if not keys_ok(pairs, PLAY_KEYS, PLAY_KEYS):
            return "ARG", []
        fid = decode_id(pairs["fixture"])
        hs = decode_int(pairs["home_score"], 0, MAX_SCORE)
        as_ = decode_int(pairs["away_score"], 0, MAX_SCORE)
        if fid is None or hs is None or as_ is None:
            return "ARG", []
        fx = self.reg.fixture(fid)
        if fx is None:
            return "NOTFOUND", []
        if fx.status != FIX_SCHED:
            return "STATE", []
        fx.status = FIX_FINAL
        fx.home_score = hs
        fx.away_score = as_
        home = self.reg.team(fx.event, fx.home)
        away = self.reg.team(fx.event, fx.away)
        home.played += 1
        away.played += 1
        home.goals_for += hs
        home.goals_against += as_
        away.goals_for += as_
        away.goals_against += hs
        result = score_result(hs, as_)
        if result == RESULT_HOME:
            home.wins += 1
            away.losses += 1
            home.points += 3
        elif result == RESULT_DRAW:
            home.draws += 1
            away.draws += 1
            home.points += 1
            away.points += 1
        else:
            away.wins += 1
            home.losses += 1
            away.points += 3
        return "", ["OK PLAY fixture=%s home=%s away=%s hs=%d as=%d result=%s"
                    % (fid, fx.home, fx.away, hs, as_, result)]

    def do_rollback(self, pairs):
        if not keys_ok(pairs, ROLL_KEYS, ROLL_KEYS):
            return "ARG", []
        count = decode_int(pairs["n"], 1, 99)
        if count is None:
            return "ARG", []
        actual, snapshot = self.journal.rollback(count)
        if snapshot is not None:
            self.reg.restore(snapshot)
        return "", ["OK ROLLBACK n=%d depth=%d" % (actual, self.journal.depth())]

    def do_report(self, pairs):
        if not keys_ok(pairs, REPORT_KEYS, ("kind",)):
            return "ARG", []
        kind = decode_enum(pairs["kind"], REPORT_KINDS)
        if kind is None:
            return "ARG", []
        if kind in ("EVENT", "TABLE"):
            if not keys_ok(pairs, ("kind", "event"), ("kind", "event")):
                return "ARG", []
            eid = decode_id(pairs["event"])
            if eid is None:
                return "ARG", []
            ev = self.reg.event(eid)
            if ev is None:
                return "NOTFOUND", []
            if kind == "EVENT":
                return "", [metrics.event_line(self.reg, ev)]
            return "", metrics.table_lines(self.reg, ev)
        if kind == "STATS":
            if not keys_ok(pairs, ("kind",), ("kind",)):
                return "ARG", []
            return "", [metrics.stats_line(self.reg)]
        if kind == "FILTER":
            if not keys_ok(pairs, ("kind", "sport", "status"), ("kind",)):
                return "ARG", []
            sport = None
            if "sport" in pairs:
                sport = decode_enum(pairs["sport"], SPORT_CODES)
                if sport is None:
                    return "ARG", []
            status = None
            if "status" in pairs:
                status = decode_enum(pairs["status"], STATUSES)
                if status is None:
                    return "ARG", []
            return "", metrics.filter_lines(self.reg, sport, status)
        if not keys_ok(pairs, ("kind", "event", "k"), ("kind", "event")):
            return "ARG", []
        eid = decode_id(pairs["event"])
        if eid is None:
            return "ARG", []
        k = decode_int(pairs.get("k", "3"), 1, 32)
        if k is None:
            return "ARG", []
        ev = self.reg.event(eid)
        if ev is None:
            return "NOTFOUND", []
        return "", metrics.top_lines(self.reg, ev, k)
