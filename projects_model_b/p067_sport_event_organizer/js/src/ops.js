"use strict";

const metrics = require("./metrics");
const { decodeEnum, decodeId, decodeInt, keysOk, SPORTS } = require("./lexer");
const {
  FIX_FINAL, FIX_SCHED, MAX_EVENTS, MAX_FIXTURES, MAX_REFS, MAX_SCORE,
  MAX_SEED, MAX_SLOT, RESULT_AWAY, RESULT_DRAW, RESULT_HOME, STATUSES,
  createEvent, createFixture, createReferee, createTeam,
  eventStatus, scoreResult, seedAllowed,
} = require("./domain");

const MUTATING = ["EVENT", "TEAM", "REF", "FIXTURE", "PLAY"];
const EVENT_KEYS = ["id", "sport", "capacity", "fee"];
const TEAM_KEYS = ["event", "team", "seed"];
const REF_KEYS = ["event", "ref", "grade"];
const FIX_KEYS = ["event", "fixture", "home", "away", "ref", "slot"];
const PLAY_KEYS = ["fixture", "home_score", "away_score"];
const ROLL_KEYS = ["n"];
const REPORT_KEYS = ["kind", "event", "sport", "status", "k"];
const REPORT_KINDS = ["EVENT", "TABLE", "STATS", "FILTER", "TOP"];

function createOperations(registry, journal) {
  const fail = (code) => ({ code, lines: [] });
  const ok = (line) => ({ code: "", lines: [line] });

  function handleEvent(pairs) {
    if (!keysOk(pairs, EVENT_KEYS, EVENT_KEYS)) {
      return fail("ARG");
    }
    const eid = decodeId(pairs.id);
    const sport = decodeEnum(pairs.sport, SPORTS);
    const capacity = decodeInt(pairs.capacity, 1, MAX_SEED);
    const fee = decodeInt(pairs.fee, 0, 100000);
    if (eid === null || sport === null || capacity === null || fee === null) {
      return fail("ARG");
    }
    if (registry.eventsCount() >= MAX_EVENTS) {
      return fail("LIMIT");
    }
    if (registry.event(eid) !== null) {
      return fail("DUP");
    }
    registry.addEvent(createEvent(eid, sport, capacity, fee));
    const status = eventStatus(0, capacity, 0);
    return ok(`OK EVENT id=${eid} sport=${sport} capacity=${capacity} fee=${fee} status=${status}`);
  }

  function handleTeam(pairs) {
    if (!keysOk(pairs, TEAM_KEYS, TEAM_KEYS)) {
      return fail("ARG");
    }
    const eid = decodeId(pairs.event);
    const tid = decodeId(pairs.team);
    const seed = decodeInt(pairs.seed, 1, MAX_SEED);
    if (eid === null || tid === null || seed === null) {
      return fail("ARG");
    }
    const ev = registry.event(eid);
    if (ev === null) {
      return fail("NOTFOUND");
    }
    const roster = registry.eventTeams(eid);
    if (roster.length >= ev.capacity) {
      return fail("LIMIT");
    }
    if (!seedAllowed(seed, ev.capacity)) {
      return fail("ARG");
    }
    if (registry.team(eid, tid) !== null) {
      return fail("DUP");
    }
    if (roster.some((tm) => tm.seed === seed)) {
      return fail("DUP");
    }
    registry.addTeam(createTeam(eid, tid, seed));
    const count = roster.length + 1;
    const status = eventStatus(count, ev.capacity, registry.finalCount(eid));
    return ok(`OK TEAM event=${eid} team=${tid} seed=${seed} count=${count} status=${status}`);
  }

  function handleRef(pairs) {
    if (!keysOk(pairs, REF_KEYS, REF_KEYS)) {
      return fail("ARG");
    }
    const eid = decodeId(pairs.event);
    const rid = decodeId(pairs.ref);
    const grade = decodeInt(pairs.grade, 1, 5);
    if (eid === null || rid === null || grade === null) {
      return fail("ARG");
    }
    if (registry.event(eid) === null) {
      return fail("NOTFOUND");
    }
    const crew = registry.eventRefs(eid);
    if (crew.length >= MAX_REFS) {
      return fail("LIMIT");
    }
    if (registry.ref(eid, rid) !== null) {
      return fail("DUP");
    }
    registry.addRef(createReferee(eid, rid, grade));
    return ok(`OK REF event=${eid} ref=${rid} grade=${grade} refs=${crew.length + 1}`);
  }

  function handleFixture(pairs) {
    if (!keysOk(pairs, FIX_KEYS, FIX_KEYS)) {
      return fail("ARG");
    }
    const eid = decodeId(pairs.event);
    const fid = decodeId(pairs.fixture);
    const home = decodeId(pairs.home);
    const away = decodeId(pairs.away);
    const rid = decodeId(pairs.ref);
    const slot = decodeInt(pairs.slot, 1, MAX_SLOT);
    if (eid === null || fid === null || home === null || away === null || rid === null || slot === null) {
      return fail("ARG");
    }
    if (registry.event(eid) === null) {
      return fail("NOTFOUND");
    }
    if (registry.team(eid, home) === null) {
      return fail("NOTFOUND");
    }
    if (registry.team(eid, away) === null) {
      return fail("NOTFOUND");
    }
    if (home === away) {
      return fail("ARG");
    }
    if (registry.ref(eid, rid) === null) {
      return fail("NOTFOUND");
    }
    const fixtures = registry.eventFixtures(eid);
    if (fixtures.length >= MAX_FIXTURES) {
      return fail("LIMIT");
    }
    if (registry.fixture(fid) !== null) {
      return fail("DUP");
    }
    if (fixtures.some((fx) => fx.slot === slot)) {
      return fail("DUP");
    }
    registry.addFixture(createFixture(eid, fid, home, away, rid, slot));
    return ok(`OK FIXTURE event=${eid} fixture=${fid} home=${home} away=${away} ` +
      `ref=${rid} slot=${slot} fixtures=${fixtures.length + 1}`);
  }

  function handlePlay(pairs) {
    if (!keysOk(pairs, PLAY_KEYS, PLAY_KEYS)) {
      return fail("ARG");
    }
    const fid = decodeId(pairs.fixture);
    const homeScore = decodeInt(pairs.home_score, 0, MAX_SCORE);
    const awayScore = decodeInt(pairs.away_score, 0, MAX_SCORE);
    if (fid === null || homeScore === null || awayScore === null) {
      return fail("ARG");
    }
    const fx = registry.fixture(fid);
    if (fx === null) {
      return fail("NOTFOUND");
    }
    if (fx.status !== FIX_SCHED) {
      return fail("STATE");
    }
    fx.status = FIX_FINAL;
    fx.homeScore = homeScore;
    fx.awayScore = awayScore;
    const home = registry.team(fx.event, fx.home);
    const away = registry.team(fx.event, fx.away);
    home.played += 1;
    away.played += 1;
    home.goalsFor += homeScore;
    home.goalsAgainst += awayScore;
    away.goalsFor += awayScore;
    away.goalsAgainst += homeScore;
    const result = scoreResult(homeScore, awayScore);
    if (result === RESULT_HOME) {
      home.wins += 1;
      away.losses += 1;
      home.points += 3;
    } else if (result === RESULT_DRAW) {
      home.draws += 1;
      away.draws += 1;
      home.points += 1;
      away.points += 1;
    } else {
      away.wins += 1;
      home.losses += 1;
      away.points += 3;
    }
    return ok(`OK PLAY fixture=${fid} home=${fx.home} away=${fx.away} hs=${homeScore} ` +
      `as=${awayScore} result=${result}`);
  }

  function handleRollback(pairs) {
    if (!keysOk(pairs, ROLL_KEYS, ROLL_KEYS)) {
      return fail("ARG");
    }
    const count = decodeInt(pairs.n, 1, 99);
    if (count === null) {
      return fail("ARG");
    }
    const { actual, snapshot } = journal.rollback(count);
    if (snapshot !== null) {
      registry.restore(snapshot);
    }
    return ok(`OK ROLLBACK n=${actual} depth=${journal.depth()}`);
  }

  function handleReport(pairs) {
    if (!keysOk(pairs, REPORT_KEYS, ["kind"])) {
      return fail("ARG");
    }
    const kind = decodeEnum(pairs.kind, REPORT_KINDS);
    if (kind === null) {
      return fail("ARG");
    }
    if (kind === "EVENT" || kind === "TABLE") {
      if (!keysOk(pairs, ["kind", "event"], ["kind", "event"])) {
        return fail("ARG");
      }
      const eid = decodeId(pairs.event);
      if (eid === null) {
        return fail("ARG");
      }
      const ev = registry.event(eid);
      if (ev === null) {
        return fail("NOTFOUND");
      }
      return { code: "", lines: kind === "EVENT" ? [metrics.eventLine(registry, ev)] : metrics.tableLines(registry, ev) };
    }
    if (kind === "STATS") {
      if (!keysOk(pairs, ["kind"], ["kind"])) {
        return fail("ARG");
      }
      return ok(metrics.statsLine(registry));
    }
    if (kind === "FILTER") {
      if (!keysOk(pairs, ["kind", "sport", "status"], ["kind"])) {
        return fail("ARG");
      }
      let sport = null;
      if (Object.prototype.hasOwnProperty.call(pairs, "sport")) {
        sport = decodeEnum(pairs.sport, SPORTS);
        if (sport === null) {
          return fail("ARG");
        }
      }
      let status = null;
      if (Object.prototype.hasOwnProperty.call(pairs, "status")) {
        status = decodeEnum(pairs.status, STATUSES);
        if (status === null) {
          return fail("ARG");
        }
      }
      return { code: "", lines: metrics.filterLines(registry, sport, status) };
    }
    if (!keysOk(pairs, ["kind", "event", "k"], ["kind", "event"])) {
      return fail("ARG");
    }
    const eid = decodeId(pairs.event);
    if (eid === null) {
      return fail("ARG");
    }
    const rawK = Object.prototype.hasOwnProperty.call(pairs, "k") ? pairs.k : "3";
    const k = decodeInt(rawK, 1, 32);
    if (k === null) {
      return fail("ARG");
    }
    const ev = registry.event(eid);
    if (ev === null) {
      return fail("NOTFOUND");
    }
    return { code: "", lines: metrics.topLines(registry, ev, k) };
  }

  const handlers = {
    EVENT: handleEvent, TEAM: handleTeam, REF: handleRef, FIXTURE: handleFixture,
    PLAY: handlePlay, ROLLBACK: handleRollback, REPORT: handleReport,
  };

  function execute(command, pairs) {
    if (command === null || pairs === null) {
      return ["ERR SYNTAX"];
    }
    const handler = handlers[command];
    if (handler === undefined) {
      return ["ERR SYNTAX"];
    }
    const snapshot = MUTATING.includes(command) ? registry.snapshot() : null;
    const outcome = handler(pairs);
    if (outcome.code.length > 0) {
      return [`ERR ${outcome.code}`];
    }
    if (snapshot !== null) {
      journal.push(snapshot);
    }
    return outcome.lines;
  }

  return { execute };
}

module.exports = { createOperations };
