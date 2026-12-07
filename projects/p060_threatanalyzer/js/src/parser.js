"use strict";

const DIGITS = "0123456789";
const STATUS_TABLE = { OPEN: 0, TRIAGED: 1, MITIGATED: 2, CLOSED: 3 };

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function validId(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 63) {
    return false;
  }
  for (const char of text) {
    if (/\s/.test(char) || char.charCodeAt(0) < 32) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text, minimum, maximum) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    if (!DIGITS.includes(body[index])) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (minimum !== undefined && value < minimum) {
    return null;
  }
  if (maximum !== undefined && value > maximum) {
    return null;
  }
  return value;
}

function parseStatus(text) {
  if (Object.prototype.hasOwnProperty.call(STATUS_TABLE, text)) {
    return STATUS_TABLE[text];
  }
  return -1;
}

function statusName(code) {
  const names = ["OPEN", "TRIAGED", "MITIGATED", "CLOSED"];
  if (code >= 0 && code < names.length) {
    return names[code];
  }
  return "OPEN";
}

function exactArgs(tokens, count) {
  return tokens.length === count;
}

function parseSign(text) {
  if (typeof text !== "string" || text.length === 0) {
    return 0;
  }
  if (text[0] === "-") {
    return -1;
  }
  if (text[0] === "+") {
    return 1;
  }
  return 0;
}

module.exports = {
  tokenize, validId, parseIntStrict, parseStatus, statusName, exactArgs, parseSign,
};
