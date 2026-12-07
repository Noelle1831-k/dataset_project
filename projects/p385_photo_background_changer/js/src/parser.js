const ID_RE = /^[A-Za-z0-9_]{1,15}$/;
const COLOR_RE = /^[A-Za-z0-9]{1,8}$/;
const INT_RE = /^[+-]?[0-9]+$/;

const MIN_DIM = 1;
const MAX_DIM = 64;
const MAX_REFINE = 16;
const MAX_RANK = 1000;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (!INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  if (value < -100000 || value > 100000) {
    return null;
  }
  return value;
}

function parseIntegerIn(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(token) {
  if (!ID_RE.test(token)) {
    return null;
  }
  return token;
}

function parseColor(token) {
  if (!COLOR_RE.test(token)) {
    return null;
  }
  return token.toLowerCase();
}

function parseCanvasHeader(args) {
  if (args.length !== 4) {
    return "ARGS";
  }
  const cid = parseId(args[0]);
  if (cid === null) {
    return "SYNTAX";
  }
  const color = parseColor(args[3]);
  if (color === null) {
    return "SYNTAX";
  }
  const w = parseIntegerIn(args[1], MIN_DIM, MAX_DIM);
  const h = parseIntegerIn(args[2], MIN_DIM, MAX_DIM);
  if (w === null || h === null) {
    return "RANGE";
  }
  return { cid, w, h, bg: color };
}

function parseRect(args) {
  if (args.length !== 5) {
    return "ARGS";
  }
  const cid = parseId(args[0]);
  if (cid === null) {
    return "SYNTAX";
  }
  const x = parseInteger(args[1]);
  const y = parseInteger(args[2]);
  const rw = parseInteger(args[3]);
  const rh = parseInteger(args[4]);
  if (x === null || y === null || rw === null || rh === null) {
    return "SYNTAX";
  }
  if (x < 0 || y < 0 || rw < 1 || rh < 1) {
    return "RANGE";
  }
  return { cid, x, y, rw, rh };
}

function parseRefine(args) {
  if (args.length !== 3) {
    return "ARGS";
  }
  const cid = parseId(args[0]);
  if (cid === null) {
    return "SYNTAX";
  }
  const mode = args[1].toLowerCase();
  if (mode !== "grow" && mode !== "shrink") {
    return "SYNTAX";
  }
  const steps = parseIntegerIn(args[2], 0, MAX_REFINE);
  if (steps === null) {
    return "RANGE";
  }
  return { cid, mode, steps };
}

function parseRank(args) {
  if (args.length < 1 || args.length > 2) {
    return "ARGS";
  }
  const k = parseIntegerIn(args[0], 1, MAX_RANK);
  if (k === null) {
    return "RANGE";
  }
  let floor = 0;
  if (args.length === 2) {
    floor = parseIntegerIn(args[1], 0, 10000);
    if (floor === null) {
      return "RANGE";
    }
  }
  return { k, floor };
}

module.exports = {
  MIN_DIM,
  MAX_DIM,
  MAX_REFINE,
  MAX_RANK,
  splitLine,
  parseInteger,
  parseIntegerIn,
  parseId,
  parseColor,
  parseCanvasHeader,
  parseRect,
  parseRefine,
  parseRank,
};
