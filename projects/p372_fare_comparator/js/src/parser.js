const MODES = ["PUBLIC", "RIDESHARE", "TAXI"];
const MAX_ID = 16;
const MAX_PLANS = 128;
const MAX_TRIPS = 128;
const MAX_HISTORY = 2048;
const MAX_LIMIT = 50;

function tokenize(line) {
  const trim = line.trim();
  return trim === "" ? [] : trim.split(/\s+/);
}

function validId(text) {
  if (text === undefined || text.length === 0 || text.length > MAX_ID) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function parseInteger(text, low, high) {
  if (text === undefined || text === "") {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function normalizeMode(text) {
  if (text === undefined) {
    return null;
  }
  const upper = text.toUpperCase();
  if (upper === "ALL") {
    return "ALL";
  }
  return MODES.includes(upper) ? upper : null;
}

function parseLimit(text) {
  return parseInteger(text, 1, MAX_LIMIT);
}

function splitCompare(tokens) {
  const tripId = tokens.length > 1 ? tokens[1] : null;
  let mode = null;
  let limit = 5;
  if (tokens.length === 3) {
    const third = tokens[2];
    if (third[0] === "-" || third[0] === "+" || (third[0] >= "0" && third[0] <= "9")) {
      const candidate = parseLimit(third);
      if (candidate === null) {
        return { error: "LIMIT" };
      }
      limit = candidate;
    } else {
      mode = normalizeMode(third);
      if (mode === null) {
        return { error: "MODE" };
      }
    }
  } else if (tokens.length === 4) {
    mode = normalizeMode(tokens[2]);
    if (mode === null) {
      return { error: "MODE" };
    }
    const candidate = parseLimit(tokens[3]);
    if (candidate === null) {
      return { error: "LIMIT" };
    }
    limit = candidate;
  } else if (tokens.length > 4) {
    return { error: "ARGS" };
  }
  return { tripId, mode, limit, error: null };
}

module.exports = {
  MODES, MAX_ID, MAX_PLANS, MAX_TRIPS, MAX_HISTORY, MAX_LIMIT,
  tokenize, validId, parseInteger, normalizeMode, parseLimit, splitCompare
};
