// Canonical token decoding and argument validation for the mosaic CLI.
const MODE_CODES = { LUMA: 0, RGB: 1, MIX: 2 };
const IDENT_MAX = 16;
const FILTER_MAX_TOP = 50;
const ROLLBACK_MAX = 1000;
const MAX_SIDE = 64;
const MAX_CELLS = 4096;
const MAX_STOCK = 900000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIdent(token) {
  return typeof token === "string" && /^[A-Za-z0-9_-]{1,16}$/.test(token);
}

function decodeUint(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 9) {
    return undefined;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return undefined;
    }
  }
  return parseInt(token, 10);
}

function decodeBounded(token, low, high) {
  const value = decodeUint(token);
  if (value === undefined || value < low || value > high) {
    return undefined;
  }
  return value;
}

function decodeColour(token) {
  return decodeBounded(token, 0, 255);
}

function decodeMode(token) {
  if (Object.prototype.hasOwnProperty.call(MODE_CODES, token)) {
    return MODE_CODES[token];
  }
  return undefined;
}

function decodeTileArgs(args) {
  if (args.length !== 4) {
    return undefined;
  }
  const r = decodeColour(args[0]);
  const g = decodeColour(args[1]);
  const b = decodeColour(args[2]);
  const stock = decodeBounded(args[3], 0, MAX_STOCK);
  if (r === undefined || g === undefined || b === undefined ||
      stock === undefined) {
    return undefined;
  }
  return { r, g, b, stock };
}

function decodeGridArgs(args) {
  if (args.length !== 2) {
    return undefined;
  }
  const cols = decodeBounded(args[0], 1, MAX_SIDE);
  const rows = decodeBounded(args[1], 1, MAX_SIDE);
  if (cols === undefined || rows === undefined || cols * rows > MAX_CELLS) {
    return undefined;
  }
  return { cols, rows };
}

function decodeWindow(args) {
  if (args.length !== 6 && args.length !== 7) {
    return { error: "ARG" };
  }
  const bounds = [];
  for (let i = 0; i < 6; i += 1) {
    const value = decodeColour(args[i]);
    if (value === undefined) {
      return { error: "ARG" };
    }
    bounds.push(value);
  }
  if (bounds[0] > bounds[3] || bounds[1] > bounds[4] || bounds[2] > bounds[5]) {
    return { error: "RANGE" };
  }
  let top = 5;
  if (args.length === 7) {
    top = decodeBounded(args[6], 1, FILTER_MAX_TOP);
    if (top === undefined) {
      return { error: "ARG" };
    }
  }
  return { bounds, top, error: undefined };
}

function decodeRollback(args) {
  if (args.length !== 2) {
    return undefined;
  }
  return decodeBounded(args[1], 1, ROLLBACK_MAX);
}

module.exports = {
  IDENT_MAX, FILTER_MAX_TOP, MAX_STOCK,
  tokenize, isIdent, decodeUint, decodeBounded, decodeColour,
  decodeMode, decodeTileArgs, decodeGridArgs, decodeWindow, decodeRollback,
};
