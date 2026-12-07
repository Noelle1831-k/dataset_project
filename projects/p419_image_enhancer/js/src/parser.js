const MAX_DIM = 64;
const MAX_IMAGES = 64;
const MAX_ID_LEN = 16;

function tokenize(line) {
  return line.split(/\s+/).filter((part) => part.length > 0);
}

function parseIntStrict(token) {
  if (typeof token !== "string" || !/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function validId(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > MAX_ID_LEN) {
    return false;
  }
  if (value === "ALL") {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(value);
}

function parseArgs(tokens, count) {
  if (tokens.length !== count) {
    return null;
  }
  const values = [];
  for (let i = 0; i < tokens.length; i += 1) {
    const number = parseIntStrict(tokens[i]);
    if (number === null) {
      return null;
    }
    values.push(number);
  }
  return values;
}

module.exports = { MAX_DIM, MAX_IMAGES, MAX_ID_LEN, tokenize, parseIntStrict, validId, parseArgs };
