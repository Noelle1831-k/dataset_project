"use strict";

const SPORT_CODES = ["SOCCER", "HOOPS", "TENNIS", "RELAY"];
const STATUS_OPEN = "OPEN";
const STATUS_FULL = "FULL";
const STATUS_LIVE = "LIVE";
const STATUSES = [STATUS_OPEN, STATUS_FULL, STATUS_LIVE];
const FIX_SCHED = "SCHED";
const FIX_FINAL = "FINAL";
const RESULT_HOME = "WIN_HOME";
const RESULT_DRAW = "DRAW";
const RESULT_AWAY = "WIN_AWAY";
const MAX_EVENTS = 32;
const MAX_REFS = 4;
const MAX_FIXTURES = 64;
const MAX_JOURNAL = 64;
const MAX_SCORE = 99;
const MAX_SLOT = 99;
const MAX_SEED = 32;

function createEvent(eid, sport, capacity, fee) {
  return { eid, sport, capacity, fee };
}

function createTeam(event, tid, seed) {
  return {
    event, tid, seed, points: 0, played: 0, wins: 0,
    draws: 0, losses: 0, goalsFor: 0, goalsAgainst: 0,
  };
}

function createReferee(event, rid, grade) {
  return { event, rid, grade };
}

function createFixture(event, fid, home, away, ref, slot) {
  return {
    event, fid, home, away, ref, slot,
    status: FIX_SCHED, homeScore: 0, awayScore: 0,
  };
}

function eventStatus(teamsCount, capacity, finalCount) {
  if (finalCount > 0) {
    return STATUS_LIVE;
  }
  if (teamsCount >= capacity) {
    return STATUS_FULL;
  }
  return STATUS_OPEN;
}

function scoreResult(homeScore, awayScore) {
  if (homeScore > awayScore) {
    return RESULT_HOME;
  }
  if (homeScore === awayScore) {
    return RESULT_DRAW;
  }
  return RESULT_AWAY;
}

function seedAllowed(seed, capacity) {
  return seed >= 1 && seed <= capacity;
}

function validGrade(grade) {
  return grade >= 1 && grade <= 5;
}

module.exports = {
  SPORT_CODES, STATUSES, STATUS_OPEN, STATUS_FULL, STATUS_LIVE,
  FIX_SCHED, FIX_FINAL, RESULT_HOME, RESULT_DRAW, RESULT_AWAY,
  MAX_EVENTS, MAX_REFS, MAX_FIXTURES, MAX_JOURNAL, MAX_SCORE, MAX_SLOT, MAX_SEED,
  createEvent, createTeam, createReferee, createFixture,
  eventStatus, scoreResult, seedAllowed, validGrade,
};
