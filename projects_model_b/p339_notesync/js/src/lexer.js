/* Token and typed-field decoding for the NoteSync+ protocol. */
const MAX_WORDS = 1000000000;
const MAX_IDENT = 32;
const MAX_TOP = 100;
const IDENT_RE = /^[A-Za-z0-9_.-]+$/;
const INT_RE = /^-?[0-9]+$/;

class Fail extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(raw) {
  const text = raw.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parseIdentifier(text, code = "ARG") {
  if (typeof text !== "string" || text.length < 1 ||
      text.length > MAX_IDENT || !IDENT_RE.test(text)) {
    throw new Fail(code);
  }
  return text;
}

function parseInteger(text, low, high, code = "TYPE") {
  if (!INT_RE.test(text)) throw new Fail(code);
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value)) throw new Fail(code);
  if (value < low || value > high) throw new Fail("RANGE");
  return value;
}

function parseOptions(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq !== token.lastIndexOf("=") || eq === token.length - 1) {
      throw new Fail("SYNTAX");
    }
    const key = token.slice(0, eq).toLowerCase();
    if (!allowed.has(key) || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new Fail("SYNTAX");
    }
    fields[key] = token.slice(eq + 1);
  }
  return fields;
}

function parseExact(tokens, count, minimum = false) {
  if ((minimum && tokens.length < count) ||
      (!minimum && tokens.length !== count)) {
    throw new Fail("ARG");
  }
  return tokens;
}

module.exports = { MAX_WORDS, MAX_TOP, Fail, tokenize, parseIdentifier,
  parseInteger, parseOptions, parseExact };
