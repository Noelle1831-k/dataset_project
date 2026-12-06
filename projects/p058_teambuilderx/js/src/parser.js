"use strict";

const MAX_ID_LEN = 31;
const MAX_NAME_LEN = 47;
const MAX_SPORT_LEN = 23;
const INT64_MAX = 9223372036854775807;

function tokenize(line) {
  const clean = line.trim();
  if (clean === "") {
    return [];
  }
  return clean.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isFinite(value) || value < -INT64_MAX || value > INT64_MAX) {
    return null;
  }
  return value;
}

function validToken(value, limit) {
  if (value === undefined || value === null) {
    return false;
  }
  return value.length >= 1 && value.length <= limit;
}

function validId(value) {
  return validToken(value, MAX_ID_LEN);
}

function validName(value) {
  return validToken(value, MAX_NAME_LEN);
}

function validSport(value) {
  return validToken(value, MAX_SPORT_LEN);
}

function validPosition(value) {
  return value === "GK" || value === "DEF" ||
    value === "MID" || value === "FWD";
}

function positionBonus(value) {
  if (value === "GK") {
    return 3;
  }
  if (value === "DEF") {
    return 5;
  }
  if (value === "MID") {
    return 4;
  }
  if (value === "FWD") {
    return 6;
  }
  return 0;
}

module.exports = {
  tokenize,
  parseInteger,
  validId,
  validName,
  validSport,
  validPosition,
  positionBonus,
};
