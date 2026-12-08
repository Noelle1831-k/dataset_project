// Protocol tokenizer and strict scalar decoding helpers.

const MAX_TOKENS = 12;
const MAX_LINE = 512;

function tokenize(line) {
  if (line.length > MAX_LINE) {
    return null;
  }
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "" || parts.length > MAX_TOKENS) {
    return null;
  }
  return parts;
}

function splitPair(token) {
  const at = token.indexOf("=");
  if (at < 0) {
    return null;
  }
  const key = token.slice(0, at).toLowerCase();
  const value = token.slice(at + 1);
  if (key === "" || value === "" || value.includes("=")) {
    return null;
  }
  return [key, value];
}

function unpackPairs(tokens, allowed, required) {
  if (tokens.length > allowed.length) {
    return null;
  }
  const values = {};
  for (const token of tokens) {
    const pair = splitPair(token);
    if (pair === null) {
      return null;
    }
    const [key, value] = pair;
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(values, key)) {
      return null;
    }
    values[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      return null;
    }
  }
  return values;
}

function toInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0 || text.length > 12) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const number = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    return null;
  }
  return number;
}

function normalized(value) {
  return String(value).toLowerCase();
}

function commandOf(tokens, allowed) {
  if (!tokens || tokens.length === 0) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  return allowed.includes(command) ? command : null;
}

module.exports = { commandOf, normalized, toInt, tokenize, unpackPairs };
