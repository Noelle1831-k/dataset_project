"use strict";

const SPORTS = ["running", "cycling", "swimming", "lifting"];
const SCORE_MIN = 0;
const SCORE_MAX = 1000;
const MINUTES_MIN = 1;
const MINUTES_MAX = 600;
const LIMIT_MIN = 1;
const LIMIT_MAX = 20;
const ROLLBACK_MIN = 1;
const ROLLBACK_MAX = 100;
const MUTATING_COMMANDS = new Set(["REGISTER", "LOG", "UPDATE", "REMOVE", "ROLLBACK"]);
const QUERY_COMMANDS = new Set(["REPORT", "RANK"]);

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validateSport(sport) {
  if (!SPORTS.includes(sport)) {
    throw new DomainError("SPORT");
  }
  return sport;
}

function makeAthlete(athleteId, sport) {
  return { athleteId, sport: validateSport(sport), records: new Map() };
}

function makePerformance(game, score, minutes, seq) {
  if (!Number.isInteger(score) || score < SCORE_MIN || score > SCORE_MAX) {
    throw new DomainError("ARG");
  }
  if (!Number.isInteger(minutes) || minutes < MINUTES_MIN || minutes > MINUTES_MAX) {
    throw new DomainError("ARG");
  }
  return { game, score, minutes, seq };
}

function orderedRecords(records) {
  return Array.from(records.values()).sort((left, right) => left.seq - right.seq);
}

module.exports = {
  SPORTS,
  SCORE_MIN,
  SCORE_MAX,
  MINUTES_MIN,
  MINUTES_MAX,
  LIMIT_MIN,
  LIMIT_MAX,
  ROLLBACK_MIN,
  ROLLBACK_MAX,
  MUTATING_COMMANDS,
  QUERY_COMMANDS,
  DomainError,
  validateSport,
  makeAthlete,
  makePerformance,
  orderedRecords,
};
