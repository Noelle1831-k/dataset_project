// Line tokenization and typed protocol argument decoding.
const MAX_MONEY = 1000000000000;

class ProtocolError extends Error {
  constructor(code, detail) {
    super(detail || "");
    this.code = code;
  }
}

function validName(value, limit) {
  if (!value || value.length > limit) return false;
  return /^[A-Za-z0-9_-]+$/.test(value);
}

function tokenize(line) {
  const text = line.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const split = token.indexOf("=");
    if (split <= 0 || split !== token.lastIndexOf("=") || split === token.length - 1) {
      throw new ProtocolError("E_SYNTAX", "field token");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!/^[a-z]+$/.test(key)) throw new ProtocolError("E_SYNTAX", "field shape");
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("E_ARG", "duplicate field");
    }
    fields[key] = value;
  }
  return { command: parts[0].toUpperCase(), fields };
}

function requireFields(fields, required = [], optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) throw new ProtocolError("E_ARG", "unknown field");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("E_ARG", "missing field");
    }
  }
  return fields;
}

function decodeInt(fields, key, minimum = -MAX_MONEY, maximum = MAX_MONEY, fallback = undefined) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback !== undefined) return fallback;
    throw new ProtocolError("E_ARG", "missing integer");
  }
  const raw = fields[key];
  if (!/^[+-]?[0-9]+$/.test(raw)) throw new ProtocolError("E_TYPE", "integer");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < minimum || value > maximum) {
    throw new ProtocolError("E_ARG", "integer range");
  }
  return value;
}

function decodeId(fields, key = "id") {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new ProtocolError("E_ARG", "missing id");
  }
  const value = fields[key];
  if (!validName(value, 24)) throw new ProtocolError("E_ARG", "id syntax");
  return value;
}

function decodeCategory(fields, key = "category") {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new ProtocolError("E_ARG", "missing category");
  }
  const value = fields[key];
  if (!validName(value, 20)) throw new ProtocolError("E_ARG", "category syntax");
  return value;
}

function decodeEnum(fields, key, choices) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new ProtocolError("E_ARG", "missing enum");
  }
  const value = fields[key].toLowerCase();
  if (!choices.includes(value)) throw new ProtocolError("E_ARG", "enum value");
  return value;
}

module.exports = {
  MAX_MONEY,
  ProtocolError,
  tokenize,
  requireFields,
  decodeInt,
  decodeId,
  decodeCategory,
  decodeEnum,
};
