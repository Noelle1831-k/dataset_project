"use strict";

const MAX_INT = 1000000000;
const ROLES = ["GK", "DEF", "MID", "FWD"];
const MAX_NAME = 20;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseUint(token, limit = MAX_INT) {
  if (!token || !/^[0-9]+$/.test(token) || token.length > 12) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < 0 || value > limit) {
    return null;
  }
  return value;
}

function validName(token) {
  if (!token || token.length > MAX_NAME) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(token);
}

function validRole(token) {
  return ROLES.includes(token);
}

module.exports = { MAX_INT, ROLES, MAX_NAME, tokenize, parseUint, validName, validRole };
