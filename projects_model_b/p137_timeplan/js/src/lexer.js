/* Line tokenizer and bounded numeric decoders for TimePlan. */
const MAX_ID_LEN = 16;
const MAX_TITLE_LEN = 24;
const NAME_CHARS = new Set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-".split(""));

function splitLine(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function validName(value, limit) {
  if (typeof value !== "string" || value.length === 0 || value.length > limit) return false;
  for (const ch of value) {
    if (!NAME_CHARS.has(ch)) return false;
  }
  return true;
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) return null;
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) return null;
    fields[key] = value;
  }
  return fields;
}

function decodeInt(raw, low, high) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > 12) return null;
  const body = raw[0] === "-" ? raw.slice(1) : raw;
  if (body.length === 0) return null;
  for (const ch of body) {
    if (ch < "0" || ch > "9") return null;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function requireKeys(fields, names) {
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(fields, name)) return false;
  }
  return true;
}

function unknownKeys(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) return true;
  }
  return false;
}

module.exports = { MAX_ID_LEN, MAX_TITLE_LEN, splitLine, validName, parseFields,
  decodeInt, requireKeys, unknownKeys };
