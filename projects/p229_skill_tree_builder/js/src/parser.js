"use strict";

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseRange(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000000000) {
      return null;
    }
  }
  value = sign * value;
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text === undefined || text === null || text.length === 0) {
    return false;
  }
  if (text.length > 32) {
    return false;
  }
  return !/\s/.test(text);
}

module.exports = { splitLine, parseRange, validName };
