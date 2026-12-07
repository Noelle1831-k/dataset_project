const INT_PATTERN = /^[+-]?[0-9]+$/;
const MAX_ABS_INT = 2000000000;
const ARITY = {
  ADD: 6, SET: 3, RESIZE: 1, DEL: 1, UNDO: 0, RANK: 1, STATS: 0,
};
const FORMATS = ["JPEG", "PNG", "GIF"];
const MODES = ["FIT", "FILL", "STRETCH"];
const ALGOS = ["NEAREST", "BILINEAR", "LANCZOS"];

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseInteger(token) {
  if (!INT_PATTERN.test(token)) {
    throw new CliError("BAD_INT");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_ABS_INT) {
    throw new CliError("BAD_INT");
  }
  return value;
}

function parseId(token) {
  const value = parseInteger(token);
  if (value < 1 || value > 999999) {
    throw new CliError("BAD_ID");
  }
  return value;
}

function parseDimension(token) {
  const value = parseInteger(token);
  if (value < 1 || value > 10000) {
    throw new CliError("BAD_DIMENSION");
  }
  return value;
}

function parseFormat(token) {
  const value = token.toUpperCase();
  if (!FORMATS.includes(value)) {
    throw new CliError("BAD_FORMAT");
  }
  return value;
}

function parseMode(token) {
  const value = token.toUpperCase();
  if (!MODES.includes(value)) {
    throw new CliError("BAD_MODE");
  }
  return value;
}

function parseAlgo(token) {
  const value = token.toUpperCase();
  if (!ALGOS.includes(value)) {
    throw new CliError("BAD_ALGO");
  }
  return value;
}

function parseCommand(line) {
  const tokens = line.split(/\s+/).filter((part) => part.length > 0);
  if (tokens.length === 0) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  if (!(command in ARITY) && command !== "LIST" && command !== "QUIT") {
    throw new CliError("UNKNOWN_COMMAND");
  }
  if (command in ARITY) {
    if (tokens.length - 1 !== ARITY[command]) {
      throw new CliError("ARG_COUNT");
    }
  } else if (command === "LIST" && tokens.length > 2) {
    throw new CliError("ARG_COUNT");
  } else if (command === "QUIT" && tokens.length !== 1) {
    throw new CliError("ARG_COUNT");
  }
  return { command, args: tokens.slice(1) };
}

module.exports = {
  CliError, parseInteger, parseId, parseDimension, parseFormat,
  parseMode, parseAlgo, parseCommand,
};
