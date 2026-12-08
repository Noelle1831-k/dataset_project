// Strict line tokenizer and typed field decoding for the CLI protocol.
const MAX_ID_LEN = 24;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,24}$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(raw) {
  const text = raw.trim();
  if (!text) {
    return undefined;
  }
  const parts = text.split(/\s+/);
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function decodeFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq === token.length - 1) {
      throw new ProtocolError("ARG");
    }
    const key = token.slice(0, eq);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("ARG");
    }
    fields[key] = token.slice(eq + 1);
  }
  return fields;
}

function requireFields(fields, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new ProtocolError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("ARG");
    }
  }
}

function parseInteger(text, low, high) {
  const digits = text.startsWith("-") ? text.slice(1) : text;
  if (!digits.length) {
    throw new ProtocolError("TYPE");
  }
  for (const ch of digits) {
    if (ch < "0" || ch > "9") {
      throw new ProtocolError("TYPE");
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("RANGE");
  }
  return value;
}

function parseId(text) {
  if (!ID_PATTERN.test(text)) {
    throw new ProtocolError("ARG");
  }
  return text;
}

function parseChoice(text, choices) {
  const value = text.toUpperCase();
  if (!choices.includes(value)) {
    throw new ProtocolError("ARG");
  }
  return value;
}

module.exports = {
  MAX_ID_LEN,
  ProtocolError,
  decodeFields,
  parseChoice,
  parseId,
  parseInteger,
  requireFields,
  splitLine,
};
