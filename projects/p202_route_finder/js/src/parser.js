const ROAD_RE = /^[A-Za-z0-9_]{1,16}$/;
const INT_RE = /^[+-]?[0-9]+$/;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function arity(args, n) {
  if (args.length !== n) {
    throw new ParseError("BAD_ARGS");
  }
}

function toInt(token) {
  if (!INT_RE.test(token)) {
    throw new ParseError("BAD_ARGS");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    throw new ParseError("DOMAIN");
  }
  return value;
}

function bounded(token, low, high) {
  const value = toInt(token);
  if (value < low || value > high) {
    throw new ParseError("DOMAIN");
  }
  return value;
}

function roadId(token) {
  if (!ROAD_RE.test(token)) {
    throw new ParseError("DOMAIN");
  }
  return token;
}

function parseAdd(args) {
  arity(args, 6);
  return { id: roadId(args[0]), a: bounded(args[1], 1, 9999),
    b: bounded(args[2], 1, 9999), distance: bounded(args[3], 1, 1000000),
    traffic: bounded(args[4], 1, 10), quality: bounded(args[5], 1, 10) };
}

function parseUpdate(args) {
  arity(args, 4);
  return { id: roadId(args[0]), distance: bounded(args[1], 1, 1000000),
    traffic: bounded(args[2], 1, 10), quality: bounded(args[3], 1, 10) };
}

function parseDelete(args) {
  arity(args, 1);
  return roadId(args[0]);
}

function parseRoute(args) {
  arity(args, 2);
  return { src: bounded(args[0], 1, 9999), dst: bounded(args[1], 1, 9999) };
}

function parseRank(args) {
  arity(args, 3);
  return { limit: bounded(args[0], 1, 2000), minQuality: bounded(args[1], 1, 10),
    maxTraffic: bounded(args[2], 1, 10) };
}

module.exports = { ParseError, parseAdd, parseUpdate, parseDelete, parseRoute, parseRank };
