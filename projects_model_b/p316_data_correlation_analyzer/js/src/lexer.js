// Line tokenizer, typed decoders and bounds validation.
const ID_RE = /^[A-Za-z0-9_]{1,16}$/;
const VAR_RE = /^[A-Za-z][A-Za-z0-9_]{0,7}$/;
const INT_RE = /^-?(0|[1-9][0-9]*)$/;

const MIN_INT = -1000;
const MAX_INT = 1000;
const MAX_TOKENS = 12;

function makeError(code, detail) {
  const error = new Error(code);
  error.code = code;
  error.detail = detail || "";
  return error;
}

function splitLine(raw) {
  const text = String(raw).trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    return { verb: "", args: [] };
  }
  return { verb: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function decodeKv(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const marks = token.split("=").length - 1;
    if (marks !== 1) {
      throw makeError("SYNTAX", token);
    }
    const at = token.indexOf("=");
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (key.length === 0 || value.length === 0) {
      throw makeError("SYNTAX", token);
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw makeError("DUP_KEY", key);
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseIntStrict(raw, code) {
  if (!INT_RE.test(raw)) {
    throw makeError("ARG", raw);
  }
  return parseInt(raw, 10);
}

function parseIntBounded(raw, low, high) {
  const value = parseIntStrict(raw, "ARG");
  if (value < low || value > high) {
    throw makeError("RANGE", raw);
  }
  return value;
}

function parseId(raw) {
  if (!ID_RE.test(raw)) {
    throw makeError("ARG", raw);
  }
  return raw;
}

function parseVar(raw) {
  if (!VAR_RE.test(raw)) {
    throw makeError("ARG", raw);
  }
  return raw;
}

function parsePositive(raw, low, high, code) {
  const value = parseIntStrict(raw, code);
  if (value < low || value > high) {
    throw makeError(code, raw);
  }
  return value;
}

module.exports = {
  ID_RE,
  VAR_RE,
  INT_RE,
  MIN_INT,
  MAX_INT,
  MAX_TOKENS,
  makeError,
  splitLine,
  splitCommand,
  decodeKv,
  parseIntStrict,
  parseIntBounded,
  parseId,
  parseVar,
  parsePositive,
};
