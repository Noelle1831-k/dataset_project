// Strict lexer for the complexity command protocol.
class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  const command = parts[0].toUpperCase();
  const pairs = {};
  for (let index = 1; index < parts.length; index += 1) {
    const raw = parts[index];
    const marker = raw.indexOf("=");
    if (marker <= 0 || marker === raw.length - 1) {
      throw new ParseError(marker < 0 ? "SYNTAX" : "ARG");
    }
    const key = raw.slice(0, marker).trim().toLowerCase();
    const value = raw.slice(marker + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ParseError("ARG");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

function parseUnsigned(value, low, high) {
  if (!value || !/^\d+$/.test(value)) {
    throw new ParseError("ARG");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new ParseError("ARG");
  }
  return number;
}

function parseChoice(value, choices) {
  const token = value.toLowerCase();
  if (!choices.includes(token)) throw new ParseError("ARG");
  return token;
}

function ensureKeys(pairs, allowed, required = []) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new ParseError("ARG");
  }
  for (const key of required) {
    if (!(key in pairs)) throw new ParseError("ARG");
  }
}

function parseMetrics(pairs, needAny = false) {
  const bounds = { loc: [1, 100000], cyclo: [1, 10000],
    depth: [0, 1000], dup: [0, 1000] };
  const values = {};
  for (const key of Object.keys(bounds)) {
    if (key in pairs) values[key] = parseUnsigned(pairs[key], ...bounds[key]);
  }
  if (needAny && Object.keys(values).length === 0) throw new ParseError("ARG");
  if ("loc" in values && "dup" in values && values.dup > values.loc) {
    throw new ParseError("ARG");
  }
  return values;
}

module.exports = { ParseError, parseLine, parseUnsigned, parseChoice,
  ensureKeys, parseMetrics };
