/* Lexical decoding for the Gravity Speedway line protocol. */

function parseInteger(text, minimum, maximum) {
  if (typeof text !== "string" || text.length === 0) {
    return undefined;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return undefined;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < minimum || value > maximum) {
    return undefined;
  }
  return value;
}

function validIdentifier(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 16) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function tokenizeLine(line) {
  return line.trim().split(/\s+/);
}

function decodeFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0].length === 0 || parts[1].length === 0) {
      return { fields: undefined, error: "ERR SYNTAX" };
    }
    const key = parts[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: undefined, error: "ERR SYNTAX" };
    }
    fields[key] = parts[1];
  }
  return { fields, error: undefined };
}

function validateFields(fields, allowed, required) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      return "ERR BAD_ARG";
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return "ERR BAD_ARG";
    }
  }
  return undefined;
}

function canonicalChoice(value, choices) {
  if (value === undefined) {
    return undefined;
  }
  const upper = value.toUpperCase();
  if (!choices.includes(upper)) {
    return undefined;
  }
  return upper;
}

module.exports = {
  parseInteger,
  validIdentifier,
  tokenizeLine,
  decodeFields,
  validateFields,
  canonicalChoice,
};
