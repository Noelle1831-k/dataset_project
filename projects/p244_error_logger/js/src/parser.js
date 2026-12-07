"use strict";

const SEV_WEIGHTS = { low: 10, med: 25, high: 50, crit: 100 };
const SEV_NAMES = { 10: "low", 25: "med", 50: "high", 100: "crit" };

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseIntToken(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let sign = 1;
  let body = token;
  if (token[0] === "-" || token[0] === "+") {
    sign = token[0] === "-" ? -1 : 1;
    body = token.slice(1);
  }
  if (!isDigits(body)) {
    return null;
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parsePosId(token) {
  const value = parseIntToken(token);
  if (value === null || value < 1 || value > 2147483647) {
    return null;
  }
  return value;
}

function validSlug(token, maxlen) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > maxlen) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function severityWeight(token) {
  if (token === undefined || token === null) {
    return -1;
  }
  if (Object.prototype.hasOwnProperty.call(SEV_WEIGHTS, token)) {
    return SEV_WEIGHTS[token];
  }
  return -1;
}

function severityName(weight) {
  if (Object.prototype.hasOwnProperty.call(SEV_NAMES, weight)) {
    return SEV_NAMES[weight];
  }
  return "low";
}

function parseMessage(tokens, start) {
  if (tokens.length <= start) {
    return null;
  }
  const joined = tokens.slice(start).join(" ");
  if (joined.length < 1 || joined.length > 200) {
    return null;
  }
  for (let i = 0; i < joined.length; i += 1) {
    const code = joined.charCodeAt(i);
    if (code < 32 || code > 126) {
      return null;
    }
  }
  return joined;
}

function validStatus(token) {
  return token === "open" || token === "resolved";
}

function validTag(token) {
  return validSlug(token, 16);
}

module.exports = {
  SEV_WEIGHTS,
  splitTokens,
  isDigits,
  parseIntToken,
  parsePosId,
  validSlug,
  severityWeight,
  severityName,
  parseMessage,
  validStatus,
  validTag,
};
