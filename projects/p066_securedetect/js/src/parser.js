"use strict";

const THREAT_TYPES = ["MALWARE", "INTRUSION", "PHISHING", "DDOS", "EXFIL"];
const STATUS_ACTIVE = "ACTIVE";
const STATUS_MITIGATED = "MITIGATED";

function tokenize(line) {
  const tokens = [];
  let buffer = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\n" || ch === "\r" || ch === "\v" || ch === "\f") {
      if (buffer) {
        tokens.push(buffer);
        buffer = "";
      }
    } else {
      buffer += ch;
    }
  }
  if (buffer) {
    tokens.push(buffer);
  }
  return tokens;
}

function parseIntToken(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    if (token[i] < "0" || token[i] > "9") {
      return null;
    }
  }
  return Number(token);
}

function validId(token) {
  if (token === undefined || token === null || token === "") {
    return false;
  }
  return !token.startsWith("#");
}

function validType(token) {
  return THREAT_TYPES.indexOf(token) >= 0;
}

function severityInRange(value) {
  return value !== null && value >= 1 && value <= 5;
}

function scoreInRange(value) {
  return value !== null && value >= 0 && value <= 1000;
}

module.exports = {
  THREAT_TYPES,
  STATUS_ACTIVE,
  STATUS_MITIGATED,
  tokenize,
  parseIntToken,
  validId,
  validType,
  severityInRange,
  scoreInRange
};
