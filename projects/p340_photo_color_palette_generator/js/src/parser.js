"use strict";

const MAX_ID_LEN = 16;
const HEX_DIGITS = "0123456789abcdef";

function tokenize(line) {
  const raw = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i].length > 0) {
      tokens.push(raw[i]);
    }
  }
  return tokens;
}

function splitCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { verb: null, args: [] };
  }
  return { verb: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseIntStrict(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-") {
    start = 1;
    if (tok.length === 1) {
      return null;
    }
  }
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  return parseInt(tok, 10);
}

function parseScalar(tok, lo, hi) {
  const value = parseIntStrict(tok);
  if (value === null || value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseId(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length < 1 || tok.length > MAX_ID_LEN) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    if (!lower && !upper && !digit && code !== 95) {
      return null;
    }
  }
  return tok;
}

function digitValue(ch) {
  const pos = HEX_DIGITS.indexOf(ch.toLowerCase());
  return pos;
}

function parseHex(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  let body = tok;
  if (body.length > 0 && body[0] === "#") {
    body = body.slice(1);
  }
  if (body.length !== 6) {
    return null;
  }
  let packed = 0;
  for (let i = 0; i < 6; i += 1) {
    const pos = digitValue(body[i]);
    if (pos < 0) {
      return null;
    }
    packed = packed * 16 + pos;
  }
  return packed;
}

function hexText(packed) {
  let digits = "";
  let value = packed;
  for (let i = 0; i < 6; i += 1) {
    digits = HEX_DIGITS[value % 16].toUpperCase() + digits;
    value = Math.floor(value / 16);
  }
  return "#" + digits;
}

function channel(packed, shift) {
  return (packed >> shift) & 0xff;
}

function packColor(red, green, blue) {
  return red * 65536 + green * 256 + blue;
}

module.exports = {
  MAX_ID_LEN,
  tokenize,
  splitCommand,
  parseIntStrict,
  parseScalar,
  parseId,
  parseHex,
  hexText,
  channel,
  packColor,
};
