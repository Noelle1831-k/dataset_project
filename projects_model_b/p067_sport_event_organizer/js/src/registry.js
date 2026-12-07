"use strict";

const { FIX_FINAL } = require("./domain");

function createRegistry() {
  let events = [];
  let teams = [];
  let refs = [];
  let fixtures = [];

  function findEvent(eid) {
    return events.find((ev) => ev.eid === eid) || null;
  }

  function findTeam(eid, tid) {
    return teams.find((tm) => tm.event === eid && tm.tid === tid) || null;
  }

  function findRef(eid, rid) {
    return refs.find((rf) => rf.event === eid && rf.rid === rid) || null;
  }

  function findFixture(fid) {
    return fixtures.find((fx) => fx.fid === fid) || null;
  }

  function eventTeams(eid) {
    return teams.filter((tm) => tm.event === eid);
  }

  function eventRefs(eid) {
    return refs.filter((rf) => rf.event === eid);
  }

  function eventFixtures(eid) {
    return fixtures.filter((fx) => fx.event === eid);
  }

  function finalCount(eid) {
    return fixtures.filter((fx) => fx.event === eid && fx.status === FIX_FINAL).length;
  }

  function eventGoals(eid) {
    let total = 0;
    for (const fx of fixtures) {
      if (fx.event === eid && fx.status === FIX_FINAL) {
        total += fx.homeScore + fx.awayScore;
      }
    }
    return total;
  }

  function snapshot() {
    return {
      events: events.map((ev) => [ev.eid, ev.sport, ev.capacity, ev.fee]),
      teams: teams.map((tm) => [tm.event, tm.tid, tm.seed, tm.points, tm.played,
        tm.wins, tm.draws, tm.losses, tm.goalsFor, tm.goalsAgainst]),
      refs: refs.map((rf) => [rf.event, rf.rid, rf.grade]),
      fixtures: fixtures.map((fx) => [fx.event, fx.fid, fx.home, fx.away, fx.ref,
        fx.slot, fx.status, fx.homeScore, fx.awayScore]),
    };
  }

  function restore(snap) {
    events = snap.events.map((row) => ({
      eid: row[0], sport: row[1], capacity: row[2], fee: row[3],
    }));
    teams = snap.teams.map((row) => ({
      event: row[0], tid: row[1], seed: row[2], points: row[3], played: row[4],
      wins: row[5], draws: row[6], losses: row[7],
      goalsFor: row[8], goalsAgainst: row[9],
    }));
    refs = snap.refs.map((row) => ({ event: row[0], rid: row[1], grade: row[2] }));
    fixtures = snap.fixtures.map((row) => ({
      event: row[0], fid: row[1], home: row[2], away: row[3], ref: row[4],
      slot: row[5], status: row[6], homeScore: row[7], awayScore: row[8],
    }));
  }

  return {
    addEvent: (ev) => events.push(ev),
    addTeam: (tm) => teams.push(tm),
    addRef: (rf) => refs.push(rf),
    addFixture: (fx) => fixtures.push(fx),
    event: findEvent, team: findTeam, ref: findRef, fixture: findFixture,
    eventTeams, eventRefs, eventFixtures, finalCount, eventGoals,
    allEvents: () => events,
    allFixtures: () => fixtures,
    eventsCount: () => events.length,
    teamsCount: () => teams.length,
    refsCount: () => refs.length,
    fixturesCount: () => fixtures.length,
    snapshot, restore,
  };
}

module.exports = { createRegistry };
