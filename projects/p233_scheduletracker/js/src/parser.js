"use strict";

const MAX_DAY = 6;
const MAX_END = 1440;
const MAX_DUR = 1440;
const MAX_PRIO = 100;
const MAX_TITLE = 20;
const MAX_ID = 16;

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function isIntToken(text) {
  if (!text || text.length === 0) {
    return false;
  }
  let body = text;
  if (text[0] === "+" || text[0] === "-") {
    body = text.slice(1);
  }
  if (body.length === 0) {
    return false;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (!isIntToken(text)) {
    throw new CommandError("E_ARG");
  }
  return Number(text);
}

function parseUint(text) {
  const value = parseInteger(text);
  if (value < 0) {
    throw new CommandError("E_DOMAIN");
  }
  return value;
}

function charsOk(text, extra) {
  if (!text || text.length === 0) {
    return false;
  }
  for (const ch of text) {
    if ((ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")) {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (extra.indexOf(ch) >= 0) {
      continue;
    }
    return false;
  }
  return true;
}

function validId(text) {
  if (typeof text !== "string" || text.length > MAX_ID) {
    return false;
  }
  return charsOk(text, "_-");
}

function validTitle(text) {
  if (typeof text !== "string" || text.length > MAX_TITLE) {
    return false;
  }
  return charsOk(text, "_-. ");
}

function requireId(text) {
  if (!validId(text)) {
    throw new CommandError("E_ARG");
  }
  return text;
}

function checkDay(value) {
  if (value < 0 || value > MAX_DAY) {
    throw new CommandError("E_DOMAIN");
  }
  return value;
}

function checkSpan(start, dur) {
  if (start < 0 || dur < 1 || dur > MAX_DUR) {
    throw new CommandError("E_DOMAIN");
  }
  if (start + dur > MAX_END) {
    throw new CommandError("E_DOMAIN");
  }
  return start + dur;
}

function checkPrio(value) {
  if (value < 1 || value > MAX_PRIO) {
    throw new CommandError("E_DOMAIN");
  }
  return value;
}

function checkStatus(text) {
  if (text === "OPEN" || text === "DONE") {
    return text;
  }
  throw new CommandError("E_ARG");
}

module.exports = {
  CommandError,
  tokenize,
  isIntToken,
  parseInteger,
  parseUint,
  validId,
  validTitle,
  requireId,
  checkDay,
  checkSpan,
  checkPrio,
  checkStatus,
};
