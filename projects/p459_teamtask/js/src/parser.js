const DIGITS = "0123456789";
const STATUSES = ["TODO", "DOING", "REVIEW", "DONE"];

function tokenize(line) {
  return line
    .trim()
    .split(/\s+/)
    .filter((token) => token.length > 0);
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (DIGITS.indexOf(body[i]) < 0) {
      return null;
    }
  }
  return sign * Number(body);
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  if (value < low) {
    return false;
  }
  return value <= high;
}

function parseStatus(text) {
  const upper = text.toUpperCase();
  for (let i = 0; i < STATUSES.length; i += 1) {
    if (STATUSES[i] === upper) {
      return upper;
    }
  }
  return null;
}

function validId(text) {
  return /^[A-Za-z0-9_-]{1,12}$/.test(text);
}

function joinTitle(tokens, start) {
  return tokens.slice(start).join(" ");
}

function splitCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  return { cmd: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  DIGITS,
  STATUSES,
  tokenize,
  parseIntStrict,
  inRange,
  parseStatus,
  validId,
  joinTitle,
  splitCommand,
};
