const MODES = ["WALK", "BUS", "METRO", "CAR", "BIKE"];
const MODE_RANK = { METRO: 0, BUS: 1, BIKE: 2, CAR: 3, WALK: 4 };

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const raw = trimmed.split(/\s+/);
  const parts = [];
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i].length > 0) {
      parts.push(raw[i]);
    }
  }
  return parts;
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return { ok: false, value: 0 };
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return { ok: false, value: 0 };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value };
}

function parseIntToken(text, low, high) {
  const parsed = parseInteger(text);
  if (!parsed.ok) {
    return { ok: false, value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return parsed;
}

function validName(text) {
  return typeof text === "string" && /^[A-Za-z0-9_-]{1,31}$/.test(text);
}

function validMode(text) {
  return MODES.includes(text);
}

function modeRank(mode) {
  if (Object.prototype.hasOwnProperty.call(MODE_RANK, mode)) {
    return MODE_RANK[mode];
  }
  return 99;
}

module.exports = { MODES, MODE_RANK, tokenize, parseInteger, parseIntToken, validName, validMode, modeRank };
