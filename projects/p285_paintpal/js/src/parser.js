"use strict";

const BRUSHES = ["PENCIL", "AIRBRUSH", "MARKER", "SPRAY"];
const BLENDS = ["NORMAL", "MULTIPLY", "SCREEN", "OVERLAY"];
const FIELDS = ["layer", "x", "y", "w", "h", "color", "brush", "size", "opacity", "blend"];
const MAX_ID = 24;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(token) {
  if (!/^\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function validId(token) {
  return /^[A-Za-z0-9_]{1,24}$/.test(token) && token.length <= MAX_ID;
}

function validColor(token) {
  return /^#[0-9a-fA-F]{6}$/.test(token);
}

function intIn(token, low, high) {
  const value = parseUint(token);
  if (value === null) {
    return [null, "ERR NUMBER"];
  }
  if (value < low || value > high) {
    return [null, "ERR RANGE"];
  }
  return [value, null];
}

function parseStroke(args) {
  if (args.length !== 11) {
    return [null, "ERR SYNTAX"];
  }
  const ident = args[0];
  if (!validId(ident)) {
    return [null, "ERR ID"];
  }
  const parsed = [];
  const specs = [[1, 0, 31], [2, 0, 10000], [3, 0, 10000], [4, 1, 10000], [5, 1, 10000]];
  for (let i = 0; i < specs.length; i += 1) {
    const spec = specs[i];
    const [value, err] = intIn(args[spec[0]], spec[1], spec[2]);
    if (err !== null) {
      return [null, err];
    }
    parsed.push(value);
  }
  const color = args[6];
  if (!validColor(color)) {
    return [null, "ERR COLOR"];
  }
  const brush = args[7];
    if (BRUSHES.indexOf(brush) < 0) {
    return [null, "ERR VALUE"];
  }
  const [size, errSize] = intIn(args[8], 1, 200);
  if (errSize !== null) {
    return [null, errSize];
  }
  const [opacity, errOpacity] = intIn(args[9], 0, 100);
  if (errOpacity !== null) {
    return [null, errOpacity];
  }
  const blend = args[10];
  if (BLENDS.indexOf(blend) < 0) {
    return [null, "ERR VALUE"];
  }
  return [{
    id: ident, layer: parsed[0], x: parsed[1], y: parsed[2], w: parsed[3], h: parsed[4],
    color, brush, size, opacity, blend,
  }, null];
}

function parseModify(args) {
  if (args.length !== 3) {
    return [null, null, "ERR SYNTAX"];
  }
  const ident = args[0];
  const field = args[1];
  const token = args[2];
  if (FIELDS.indexOf(field) < 0) {
    return [null, null, "ERR FIELD"];
  }
  if (field === "color") {
    return validColor(token) ? [ident, token, null] : [null, null, "ERR COLOR"];
  }
  if (field === "brush") {
    return BRUSHES.indexOf(token) >= 0 ? [ident, token, null] : [null, null, "ERR VALUE"];
  }
  if (field === "blend") {
    return BLENDS.indexOf(token) >= 0 ? [ident, token, null] : [null, null, "ERR VALUE"];
  }
  let low = 0;
  let high = 10000;
  if (field === "layer") {
    low = 0;
    high = 31;
  } else if (field === "w" || field === "h") {
    low = 1;
  } else if (field === "size") {
    low = 1;
    high = 200;
  } else if (field === "opacity") {
    high = 100;
  }
  const [value, err] = intIn(token, low, high);
  return err === null ? [ident, value, null] : [null, null, err];
}

function parseFilterLayer(token) {
  if (token === "ALL") {
    return [-1, null];
  }
  return intIn(token, 0, 31);
}

function parseFilterBlend(token) {
  if (token === "ALL") {
    return ["ALL", null];
  }
  return BLENDS.indexOf(token) >= 0 ? [token, null] : [null, "ERR VALUE"];
}

module.exports = {
  BRUSHES, BLENDS, FIELDS, tokenize, parseUint, validId, validColor,
  intIn, parseStroke, parseModify, parseFilterLayer, parseFilterBlend,
};
