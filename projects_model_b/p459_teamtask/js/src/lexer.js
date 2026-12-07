"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function isInteger(token) {
  const body = token.startsWith("-") ? token.slice(1) : token;
  return body.length > 0 && /^[0-9]+$/.test(body);
}

function parseIntStrict(token) {
  return isInteger(token) ? Number(token) : null;
}

function boundedInteger(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null) {
    return { value: null, error: "SYNTAX" };
  }
  if (value < low || value > high) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: null };
}

function validIdentifier(token) {
  return typeof token === "string" && token.length > 0 && token.length <= 32 &&
    /^[A-Za-z0-9_-]+$/.test(token);
}

function splitAssignment(token) {
  const marker = token.indexOf("=");
  if (marker <= 0 || marker === token.length - 1) {
    return { key: null, value: null };
  }
  return { key: token.slice(0, marker), value: token.slice(marker + 1) };
}

module.exports = {
  tokenize, isInteger, parseIntStrict, boundedInteger, validIdentifier, splitAssignment,
};
