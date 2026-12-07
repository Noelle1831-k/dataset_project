'use strict';

const LIMIT = 1000000000;
const NAME_MAX = 16;
const MAX_POW = 12;
const NAME_RE = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;

function tokenize(line) {
  const raw = line.trim();
  if (raw === '') {
    return [];
  }
  return raw.split(/\s+/).filter((tok) => tok.length > 0);
}

function isComment(tokens) {
  if (tokens.length === 0) {
    return true;
  }
  return tokens[0].startsWith('#');
}

function isName(tok) {
  if (!tok || tok.length > NAME_MAX) {
    return false;
  }
  return NAME_RE.test(tok);
}

function parseInteger(tok) {
  if (!tok) {
    return { ok: false, value: 0 };
  }
  let body = tok;
  let sign = 1;
  if (body[0] === '+' || body[0] === '-') {
    if (body[0] === '-') {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 10) {
    return { ok: false, value: 0 };
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value) || Math.abs(value) > LIMIT) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value };
}

function truncDiv(a, b) {
  if (b === 0) {
    return 0;
  }
  const negative = (a < 0) !== (b < 0);
  const q = Math.floor(Math.abs(a) / Math.abs(b));
  return negative && q !== 0 ? -q : q;
}

const OPS = {
  ADD: 'ADD', SUB: 'SUB', MUL: 'MUL', DIV: 'DIV',
  MOD: 'MOD', POW: 'POW', PCT: 'PCT',
};

function opCode(tok) {
  if (!tok) {
    return null;
  }
  const key = tok.toUpperCase();
  return OPS[key] || null;
}

function parseBound(tok, low, high) {
  const parsed = parseInteger(tok);
  if (!parsed.ok) {
    return { ok: false, value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { ok: false, value: parsed.value };
  }
  return { ok: true, value: parsed.value };
}

module.exports = {
  LIMIT, NAME_MAX, MAX_POW,
  tokenize, isComment, isName, parseInteger, truncDiv, opCode, parseBound,
};
