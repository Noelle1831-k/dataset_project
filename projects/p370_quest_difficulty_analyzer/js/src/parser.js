"use strict";

const MAX_ENEMY = 10000;
const MAX_SKILLS = 100;
const MAX_TIME = 10000;
const MIN_TIME = 1;
const MAX_LIMIT = 10000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  if (!/^\d+$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  if (value > 1000000000) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  return /^[A-Za-z0-9_-]{1,32}$/.test(token);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function parseQuestParams(tokens) {
  if (tokens.length !== 3) {
    return null;
  }
  const enemy = parseUint(tokens[0]);
  const skills = parseUint(tokens[1]);
  const limit = parseUint(tokens[2]);
  if (enemy === null || skills === null || limit === null) {
    return null;
  }
  return { enemy, skills, limit };
}

function paramsInRange(params) {
  if (params === null) {
    return false;
  }
  if (!inRange(params.enemy, 0, MAX_ENEMY)) {
    return false;
  }
  if (!inRange(params.skills, 0, MAX_SKILLS)) {
    return false;
  }
  if (!inRange(params.limit, MIN_TIME, MAX_TIME)) {
    return false;
  }
  return true;
}

module.exports = {
  MAX_ENEMY,
  MAX_SKILLS,
  MAX_TIME,
  MIN_TIME,
  MAX_LIMIT,
  tokenize,
  parseUint,
  validId,
  inRange,
  parseQuestParams,
  paramsInRange,
};
