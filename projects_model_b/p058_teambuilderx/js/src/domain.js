"use strict";

const {
  InputError, parseInteger, parseWord, requireRole, requireSport,
} = require("./lexer");

const ACTIVE = "ACTIVE";
const MAX_RATING = 99;
const MAX_SALARY = 50000;

class Athlete {
  constructor(ident, sport, role, rating, salary, sessions = 0) {
    this.ident = ident;
    this.sport = sport;
    this.role = role;
    this.rating = rating;
    this.salary = salary;
    this.sessions = sessions;
  }

  train(delta) {
    this.rating = Math.min(MAX_RATING, this.rating + delta);
    this.sessions += 1;
    return this.rating;
  }

  asTuple() {
    return [this.ident, this.sport, this.role, this.rating, this.salary, this.sessions];
  }
}

function buildAthlete(tokens) {
  if (tokens.length !== 5) throw new InputError("BAD_SYNTAX");
  const ident = parseWord(tokens[0], 1, 12);
  const sport = requireSport(tokens[1]);
  const role = requireRole(tokens[2]);
  const rating = parseInteger(tokens[3], 1, MAX_RATING);
  const salary = parseInteger(tokens[4], 0, MAX_SALARY);
  return new Athlete(ident, sport, role, rating, salary);
}

function restoreAthlete(values) {
  return new Athlete(values[0], values[1], values[2], values[3], values[4], values[5]);
}

function ratingBand(rating) {
  if (rating >= 85) return "elite";
  if (rating >= 70) return "strong";
  if (rating >= 50) return "solid";
  return "developing";
}

module.exports = {
  ACTIVE, MAX_RATING, MAX_SALARY, Athlete, buildAthlete, restoreAthlete, ratingBand,
};
