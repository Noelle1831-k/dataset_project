"use strict";

const MAX_ABS = 1000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === "") {
    return { ok: false, value: 0 };
  }
  let sign = 1;
  let start = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    if (tok[0] === "-") {
      sign = -1;
    }
    start = 1;
  }
  if (start >= tok.length) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  for (let idx = start; idx < tok.length; idx += 1) {
    const code = tok.charCodeAt(idx);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (code - 48);
    if (value > MAX_ABS) {
      return { ok: false, value: 0 };
    }
  }
  return { ok: true, value: sign * value };
}

function parseDims(toks) {
  if (toks.length !== 2) {
    return { ok: false, rows: 0, cols: 0 };
  }
  const first = parseInteger(toks[0]);
  const second = parseInteger(toks[1]);
  if (!first.ok || !second.ok) {
    return { ok: false, rows: 0, cols: 0 };
  }
  return { ok: true, rows: first.value, cols: second.value };
}

function parseCell(toks) {
  if (toks.length !== 2) {
    return { ok: false, row: 0, col: 0 };
  }
  const first = parseInteger(toks[0]);
  const second = parseInteger(toks[1]);
  if (!first.ok || !second.ok) {
    return { ok: false, row: 0, col: 0 };
  }
  return { ok: true, row: first.value, col: second.value };
}

function parseValue(toks, index) {
  if (index >= toks.length) {
    return { ok: false, value: 0 };
  }
  return parseInteger(toks[index]);
}

module.exports = {
  MAX_ABS,
  tokenize,
  parseInteger,
  parseDims,
  parseCell,
  parseValue,
};
