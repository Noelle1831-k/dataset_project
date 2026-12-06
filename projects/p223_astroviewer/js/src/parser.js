"use strict";

const KINDS = ["star", "planet", "galaxy", "nebula"];
const MAX_ID = 999999;
const MAX_OBJECTS = 512;

function tokenize(line) {
  const tokens = [];
  let buf = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\v" || ch === "\f") {
      if (buf.length > 0) {
        tokens.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (buf.length > 0) {
    tokens.push(buf);
  }
  return tokens;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return { ok: false, value: 0 };
  }
  let i = 0;
  let sign = 1;
  if (tok[0] === "-") {
    sign = -1;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  if (i === tok.length) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  while (i < tok.length) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (code - 48);
    if (value > 4000000000) {
      return { ok: false, value: 0 };
    }
    i += 1;
  }
  return { ok: true, value: sign * value };
}

function inRange(value, low, high) {
  if (value < low) {
    return false;
  }
  if (value > high) {
    return false;
  }
  return true;
}

function lower(text) {
  let out = "";
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code >= 65 && code <= 90) {
      out += String.fromCharCode(code + 32);
    } else {
      out += text[i];
    }
  }
  return out;
}

function isLowerWord(tok, maxLen) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > maxLen) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    return false;
  }
  return true;
}

function parseKind(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const low = lower(tok);
  for (let i = 0; i < KINDS.length; i += 1) {
    if (KINDS[i] === low) {
      return low;
    }
  }
  return null;
}

function startsWith(text, prefix) {
  if (prefix.length > text.length) {
    return false;
  }
  let i = 0;
  while (i < prefix.length) {
    if (text[i] !== prefix[i]) {
      return false;
    }
    i += 1;
  }
  return true;
}

module.exports = {
  KINDS,
  MAX_ID,
  MAX_OBJECTS,
  tokenize,
  parseInteger,
  inRange,
  lower,
  isLowerWord,
  parseKind,
  startsWith,
};
