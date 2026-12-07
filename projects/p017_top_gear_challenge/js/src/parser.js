const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const DIGIT_PATTERN = /^[0-9]+$/;

function tokenize(line) {
  return line.split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(text, low, high) {
  if (!text) {
    return null;
  }
  let sign = 1;
  let body = text;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    body = text.slice(1);
  }
  if (!DIGIT_PATTERN.test(body)) {
    return null;
  }
  const value = sign * parseInt(body, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text) {
  return ID_PATTERN.test(text);
}

function splitCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return { command: tokens[0], args: tokens.slice(1) };
}

module.exports = { tokenize, parseInteger, parseId, splitCommand };
