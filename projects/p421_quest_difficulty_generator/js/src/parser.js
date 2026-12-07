const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;
const COMMAND_ARITY = {
  INIT: [0, 1],
  ADD: [5, 5],
  UPDATE: [3, 3],
  DELETE: [1, 1],
  UNDO: [0, 0],
  QUERY: [1, 1],
  LIST: [1, 1],
  TOP: [1, 1],
  STATS: [0, 0],
  QUIT: [0, 0],
};

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function validId(text) {
  return typeof text === "string" && ID_PATTERN.test(text);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return [null, "ARG"];
  }
  let position = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    position = 1;
  }
  if (position === text.length) {
    return [null, "ARG"];
  }
  let value = 0;
  while (position < text.length) {
    const code = text.charCodeAt(position);
    if (code < 48 || code > 57) {
      return [null, "ARG"];
    }
    value = value * 10 + (code - 48);
    position += 1;
  }
  return [sign * value, null];
}

function parseRange(text, low, high) {
  const [value, error] = parseInteger(text);
  if (error !== null) {
    return [null, error];
  }
  if (value < low || value > high) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function parseField(text) {
  const field = text.toLowerCase();
  if (field !== "tier" && field !== "enemy" && field !== "skill" && field !== "time") {
    return [null, "ARG"];
  }
  return [field, null];
}

function fieldRange(field) {
  if (field === "tier") {
    return [1, 5];
  }
  if (field === "enemy" || field === "skill") {
    return [1, 1000];
  }
  return [1, 300];
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    return [null, "SYNTAX"];
  }
  const command = tokens[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(COMMAND_ARITY, command)) {
    return [null, "SYNTAX"];
  }
  const [low, high] = COMMAND_ARITY[command];
  const count = tokens.length - 1;
  if (count < low || count > high) {
    return [null, "SYNTAX"];
  }
  return [command, null];
}

function parseTierSpec(text) {
  if (text.toUpperCase() === "ALL") {
    return [0, null];
  }
  return parseRange(text, 1, 5);
}

module.exports = {
  tokenize,
  validId,
  parseInteger,
  parseRange,
  parseField,
  fieldRange,
  parseCommand,
  parseTierSpec,
};
