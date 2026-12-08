// Strict line tokens, safe integer decoding and argument validation.
const MAX_SAFE = Number.MAX_SAFE_INTEGER;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(text) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function parseKeyValues(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 1) {
      return { ok: false, bad: token, fields: {} };
    }
    const key = token.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, bad: token, fields: {} };
    }
    fields[key] = token.slice(at + 1);
  }
  return { ok: true, bad: null, fields };
}

function intField(fields, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return fallback;
  }
  const value = parseInteger(fields[key]);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function rejectExtra(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      return key;
    }
  }
  return null;
}

module.exports = { tokenize, parseInteger, parseKeyValues, intField, rejectExtra, MAX_SAFE };
