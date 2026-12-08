// Strict tokenizer and key=value argument decoders.
const INT_RE = /^[+-]?[0-9]+$/;
const WORD_RE = /^[A-Za-z][A-Za-z0-9]*$/;
const ID_RE = /^[A-Za-z0-9_.:-]+$/;

function protocolError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parsePairs(tokens) {
  const params = {};
  for (const token of tokens) {
    const splitAt = token.indexOf("=");
    if (splitAt < 0) {
      throw protocolError("SYNTAX");
    }
    const key = token.slice(0, splitAt).toLowerCase();
    const value = token.slice(splitAt + 1);
    if (key === "" || value === "") {
      throw protocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(params, key)) {
      throw protocolError("SYNTAX");
    }
    params[key] = value;
  }
  return params;
}

function parseLine(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return null;
  }
  const verb = tokens[0].toUpperCase();
  if (!WORD_RE.test(verb)) {
    throw protocolError("SYNTAX");
  }
  return { verb, params: parsePairs(tokens.slice(1)) };
}

function ensureKeys(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.has(key)) {
      throw protocolError("ARG");
    }
  }
}

function decodeInt(params, key, defaultValue, low, high, required) {
  if (!Object.prototype.hasOwnProperty.call(params, key)) {
    if (required) {
      throw protocolError("ARG");
    }
    return defaultValue;
  }
  const text = params[key];
  if (!INT_RE.test(text)) {
    throw protocolError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw protocolError("RANGE");
  }
  if (low !== undefined && value < low) {
    throw protocolError("RANGE");
  }
  if (high !== undefined && value > high) {
    throw protocolError("RANGE");
  }
  return value;
}

function decodeId(params, key = "id") {
  if (!Object.prototype.hasOwnProperty.call(params, key)) {
    throw protocolError("ARG");
  }
  const value = params[key];
  if (!ID_RE.test(value)) {
    throw protocolError("ARG");
  }
  return value;
}

function decodeName(params, key = "name") {
  return decodeId(params, key);
}

module.exports = {
  protocolError,
  splitTokens,
  parseLine,
  ensureKeys,
  decodeInt,
  decodeId,
  decodeName,
};
