/* Line tokenizer, typed decoders and syntax guards. */

const MAX_NAME_LEN = 32;
const NAME_RE = /^[a-z0-9_-]+$/;
const KEY_RE = /^[a-z_]+$/;
const DIGITS_RE = /^[0-9]+$/;
const WORD_RE = /^[A-Za-z]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/).filter((token) => token.length > 0);
}

function splitFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      throw new ProtocolError("SYNTAX");
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (key === "" || value === "" || !KEY_RE.test(key)) {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

function decodeName(text) {
  const lowered = text.toLowerCase();
  if (lowered.length < 1 || lowered.length > MAX_NAME_LEN || !NAME_RE.test(lowered)) {
    throw new ProtocolError("BAD_ARG");
  }
  return lowered;
}

function decodeId(text) {
  const lowered = text.toLowerCase();
  if (text.length < 1 || text.length > MAX_NAME_LEN || !NAME_RE.test(lowered)) {
    throw new ProtocolError("BAD_ARG");
  }
  return text;
}

function decodeInt(text, low, high) {
  if (!DIGITS_RE.test(text)) {
    throw new ProtocolError("BAD_ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("BAD_ARG");
  }
  return value;
}

function requireKeys(fields, required, optional) {
  const allowed = required.concat(optional || []);
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
  for (const key of Object.keys(fields)) {
    if (allowed.indexOf(key) < 0) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    throw new ProtocolError("SYNTAX");
  }
  const command = tokens[0];
  if (!WORD_RE.test(command)) {
    throw new ProtocolError("SYNTAX");
  }
  return { command: command.toUpperCase(), fields: splitFields(tokens.slice(1)) };
}

module.exports = {
  ProtocolError,
  tokenize,
  splitFields,
  decodeName,
  decodeId,
  decodeInt,
  requireKeys,
  parseLine,
};
