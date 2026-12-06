const SHOT_TYPES = { "2PT": 0, "3PT": 1, "FT": 2 };
const STATUSES = { all: 0, made: 1, missed: 2 };
const METRICS = { accuracy: 0, points: 1, volume: 2 };

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseUint(token, low, high) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let value = 0;
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > high) {
      return null;
    }
  }
  if (value < low) {
    return null;
  }
  return value;
}

function validName(token) {
  if (token === undefined || token === null || token.length === 0 || token.length > 32) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const letter = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    const extra = token[index] === "_" || token[index] === "-" || token[index] === ".";
    if (!letter && !digit && !extra) {
      return false;
    }
  }
  return true;
}

function parseType(token) {
  if (!(token in SHOT_TYPES)) {
    return null;
  }
  return SHOT_TYPES[token];
}

function parseStatus(token) {
  if (!(token in STATUSES)) {
    return null;
  }
  return STATUSES[token];
}

function parseMetric(token) {
  if (!(token in METRICS)) {
    return null;
  }
  return METRICS[token];
}

function parseShotArgs(tokens) {
  if (tokens.length !== 5) {
    return null;
  }
  const ident = tokens[0];
  const player = tokens[1];
  if (!validName(ident) || !validName(player)) {
    return null;
  }
  const type = parseType(tokens[2]);
  const distance = parseUint(tokens[3], 0, 99);
  const made = parseUint(tokens[4], 0, 1);
  if (type === null || distance === null || made === null) {
    return null;
  }
  return { id: ident, player, type, distance, made };
}

module.exports = {
  tokenize,
  parseUint,
  validName,
  parseType,
  parseStatus,
  parseMetric,
  parseShotArgs,
};
