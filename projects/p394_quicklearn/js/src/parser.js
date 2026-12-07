"use strict";

const MAX_TOKEN_LEN = 9;
const ID_MAX = 24;

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (const part of parts) {
    if (part.length > 0) {
      tokens.push(part);
    }
  }
  return tokens;
}

function isDigitCode(code) {
  return code >= 48 && code <= 57;
}

function isAlphaCode(code) {
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length === 0 || tok.length > MAX_TOKEN_LEN) {
    return null;
  }
  let i = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  while (i < tok.length) {
    if (!isDigitCode(tok.charCodeAt(i))) {
      return null;
    }
    i += 1;
  }
  return Number(tok);
}

function parseRange(tok, lo, hi) {
  const value = parseInteger(tok);
  if (value === null) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseId(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length === 0 || tok.length > ID_MAX) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (isAlphaCode(code) || isDigitCode(code)) {
      continue;
    }
    if (code === 95 || code === 45) {
      continue;
    }
    return null;
  }
  return tok;
}

function parseCategory(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length === 0 || tok.length > ID_MAX) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (isAlphaCode(code) || isDigitCode(code) || code === 95) {
      continue;
    }
    return null;
  }
  return tok;
}

function joinTitle(tokens, start) {
  if (start >= tokens.length) {
    return "";
  }
  return tokens.slice(start).join(" ").trim();
}

module.exports = {
  tokenize,
  parseInteger,
  parseRange,
  parseId,
  parseCategory,
  joinTitle
};
