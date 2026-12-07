// Strict line tokenizer and primitive decoders for the photo-mask CLI.

const MAX_TOKENS = 8;
const ID_MAX = 24;
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

function tokenizeLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  const tokens = trimmed.split(/\s+/);
  if (tokens.length > MAX_TOKENS) {
    return null;
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (body[i] < "0" || body[i] > "9") {
      return null;
    }
  }
  return sign * parseInt(body, 10);
}

function parseId(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  if (text.length > ID_MAX) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (ID_CHARS.indexOf(text[i]) < 0) {
      return null;
    }
  }
  return text;
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = { MAX_TOKENS, tokenizeLine, parseInteger, parseId, parseRange };
