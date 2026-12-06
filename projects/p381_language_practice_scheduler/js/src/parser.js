"use strict";

const MAX_ID_LEN = 32;
const MAX_SKILL_LEN = 24;
const MAX_MINUTES = 1440;
const MAX_PRIORITY = 5;
const MAX_BUDGET = 100000;
const MAX_TOP_K = 100;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;
const SKILL_PATTERN = /^[A-Za-z]+$/;

function isBlank(line) {
  return line.trim().length === 0;
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function numericBody(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  return Number(token);
}

function parseBounded(token, low, high) {
  const value = numericBody(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > MAX_ID_LEN) {
    return false;
  }
  return ID_PATTERN.test(token);
}

function validSkill(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > MAX_SKILL_LEN) {
    return false;
  }
  return SKILL_PATTERN.test(token);
}

function parseAdd(tokens) {
  if (tokens.length !== 5) {
    return { error: "ERR SYNTAX", payload: null };
  }
  if (!validId(tokens[1]) || !validSkill(tokens[2])) {
    return { error: "ERR ARG", payload: null };
  }
  const minutes = parseBounded(tokens[3], 1, MAX_MINUTES);
  const priority = parseBounded(tokens[4], 1, MAX_PRIORITY);
  if (minutes === null || priority === null) {
    return { error: "ERR RANGE", payload: null };
  }
  return { error: null, payload: { sid: tokens[1], skill: tokens[2], minutes, priority } };
}

function parseLog(tokens) {
  if (tokens.length !== 3) {
    return { error: "ERR SYNTAX", payload: null };
  }
  if (!validId(tokens[1])) {
    return { error: "ERR ARG", payload: null };
  }
  const minutes = parseBounded(tokens[2], 1, MAX_MINUTES);
  if (minutes === null) {
    return { error: "ERR RANGE", payload: null };
  }
  return { error: null, payload: { sid: tokens[1], minutes } };
}

function parseUpd(tokens) {
  if (tokens.length !== 4) {
    return { error: "ERR SYNTAX", payload: null };
  }
  if (!validId(tokens[1])) {
    return { error: "ERR ARG", payload: null };
  }
  const minutes = parseBounded(tokens[2], 1, MAX_MINUTES);
  const priority = parseBounded(tokens[3], 1, MAX_PRIORITY);
  if (minutes === null || priority === null) {
    return { error: "ERR RANGE", payload: null };
  }
  return { error: null, payload: { sid: tokens[1], minutes, priority } };
}

function parseDel(tokens) {
  if (tokens.length !== 2) {
    return { error: "ERR SYNTAX", payload: null };
  }
  if (!validId(tokens[1])) {
    return { error: "ERR ARG", payload: null };
  }
  return { error: null, payload: { sid: tokens[1] } };
}

function parseQuery(tokens) {
  if (tokens.length === 2) {
    if (!validSkill(tokens[1])) {
      return { error: "ERR ARG", payload: null };
    }
    return { error: null, payload: { skill: tokens[1], floor: 1 } };
  }
  if (tokens.length === 3) {
    if (!validSkill(tokens[1])) {
      return { error: "ERR ARG", payload: null };
    }
    const floor = parseBounded(tokens[2], 1, MAX_PRIORITY);
    if (floor === null) {
      return { error: "ERR RANGE", payload: null };
    }
    return { error: null, payload: { skill: tokens[1], floor } };
  }
  return { error: "ERR SYNTAX", payload: null };
}

function parsePlan(tokens) {
  if (tokens.length !== 2) {
    return { error: "ERR SYNTAX", payload: null };
  }
  const budget = parseBounded(tokens[1], 0, MAX_BUDGET);
  if (budget === null) {
    return { error: "ERR RANGE", payload: null };
  }
  return { error: null, payload: { budget } };
}

function parseRank(tokens) {
  if (tokens.length !== 2) {
    return { error: "ERR SYNTAX", payload: null };
  }
  const topK = parseBounded(tokens[1], 1, MAX_TOP_K);
  if (topK === null) {
    return { error: "ERR RANGE", payload: null };
  }
  return { error: null, payload: { topK } };
}

module.exports = {
  MAX_MINUTES,
  MAX_PRIORITY,
  isBlank,
  tokenize,
  parseBounded,
  validId,
  validSkill,
  parseAdd,
  parseLog,
  parseUpd,
  parseDel,
  parseQuery,
  parsePlan,
  parseRank,
};
