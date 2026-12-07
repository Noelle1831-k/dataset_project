function parseCommand(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 0 || tokens[0] === "") {
    return { command: null, args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseInteger(token, low, high) {
  if (typeof token !== "string") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parsePair(args, lowA, highA, lowB, highB) {
  if (args.length !== 2) {
    return null;
  }
  const first = parseInteger(args[0], lowA, highA);
  const second = parseInteger(args[1], lowB, highB);
  if (first === null || second === null) {
    return null;
  }
  return [first, second];
}

function parseSingle(args, low, high) {
  if (args.length !== 1) {
    return null;
  }
  return parseInteger(args[0], low, high);
}

function hasNoArgs(args) {
  return args.length === 0;
}

module.exports = {
  parseCommand,
  parseInteger,
  parsePair,
  parseSingle,
  hasNoArgs,
};
