"use strict";

const MAX_INT = 1000000000;

function splitLine(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(token) {
  if (token === null || token === undefined || token === "") {
    return null;
  }
  let sign = 1;
  let body = token;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_INT) {
    return null;
  }
  return value;
}

function parsePositive(token, limit) {
  const safeLimit = limit === undefined ? 1000000 : limit;
  const value = parseInteger(token);
  if (value === null || value <= 0 || value > safeLimit) {
    return null;
  }
  return value;
}

function parseCount(token, defaultValue, limit) {
  const safeLimit = limit === undefined ? 100 : limit;
  if (token === null || token === undefined) {
    return defaultValue;
  }
  const value = parseInteger(token);
  if (value === null || value < 1 || value > safeLimit) {
    return null;
  }
  return value;
}

module.exports = { splitLine, parseInteger, parsePositive, parseCount };
