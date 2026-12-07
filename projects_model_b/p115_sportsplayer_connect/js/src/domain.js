"use strict";

const lexer = require("./lexer");

const ACTIVE = "ACTIVE";

function createAthlete(aid, name, sport, skill, avail) {
  return {
    id: aid,
    name: name,
    sport: sport,
    skill: skill,
    avail: avail,
    matches: 0,
    status: ACTIVE
  };
}

function copyAthlete(source) {
  return {
    id: source.id,
    name: source.name,
    sport: source.sport,
    skill: source.skill,
    avail: source.avail,
    matches: source.matches,
    status: source.status
  };
}

function decodeAthlete(tokens) {
  if (tokens.length !== 5) {
    return { athlete: undefined, error: "SYNTAX" };
  }
  const aid = lexer.parseInteger(tokens[0], 1, 9999);
  const skill = lexer.parseInteger(tokens[3], 1, 10);
  const avail = lexer.parseInteger(tokens[4], 1, 40);
  if (aid === undefined || skill === undefined || avail === undefined) {
    return { athlete: undefined, error: "ARG" };
  }
  if (!lexer.isName(tokens[1]) || !lexer.isSport(tokens[2])) {
    return { athlete: undefined, error: "ARG" };
  }
  return {
    athlete: createAthlete(aid, tokens[1], tokens[2], skill, avail),
    error: undefined
  };
}

function applyField(athlete, field, raw) {
  if (field === "name") {
    if (!lexer.isName(raw)) {
      return "ARG";
    }
    athlete.name = raw;
  } else if (field === "sport") {
    if (!lexer.isSport(raw)) {
      return "ARG";
    }
    athlete.sport = raw;
  } else if (field === "skill") {
    const value = lexer.parseInteger(raw, 1, 10);
    if (value === undefined) {
      return "ARG";
    }
    athlete.skill = value;
  } else if (field === "avail") {
    const value = lexer.parseInteger(raw, 1, 40);
    if (value === undefined) {
      return "ARG";
    }
    athlete.avail = value;
  } else {
    return "FIELD";
  }
  return undefined;
}

function athleteLine(athlete) {
  return `ATHLETE ${athlete.id} ${athlete.name} ${athlete.sport} ` +
    `${athlete.skill} ${athlete.avail} ${athlete.matches}`;
}

function canMatch(left, right) {
  return left.id !== right.id && left.sport === right.sport &&
    left.status === ACTIVE && right.status === ACTIVE;
}

module.exports = {
  ACTIVE,
  createAthlete,
  copyAthlete,
  decodeAthlete,
  applyField,
  athleteLine,
  canMatch
};
