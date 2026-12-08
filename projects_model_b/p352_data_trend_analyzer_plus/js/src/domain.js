// Domain entities, bounds, and stable status labels.
const MAX_SERIES = 64;
const MAX_POINTS = 48;
const MAX_ID = 12;
const MAX_LABEL = 16;
const VALUE_MIN = -1000000;
const VALUE_MAX = 1000000;
const HORIZON_MAX = 12;
const TOP_MAX = 64;

const ST = Object.freeze({
  OK: 0, ARG: 1, NOT_FOUND: 2, EMPTY: 3, RANGE: 4,
  LIMIT: 5, DUP: 6, BAD_ID: 7
});

const STATUS_TEXT = Object.freeze({
  1: "ARG", 2: "NOT_FOUND", 3: "EMPTY", 4: "RANGE",
  5: "LIMIT", 6: "DUP_ID", 7: "BAD_ID"
});

function validToken(text, maximum) {
  if (typeof text !== "string" || text.length === 0 || text.length > maximum) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function createSeries(seriesId, label) {
  if (!validToken(seriesId, MAX_ID) || !validToken(label, MAX_LABEL)) {
    return null;
  }
  return { seriesId, label, values: [] };
}

function appendValue(series, value) {
  if (series.values.length >= MAX_POINTS) {
    return false;
  }
  series.values.push(value);
  return true;
}

module.exports = {
  MAX_SERIES, MAX_POINTS, MAX_ID, MAX_LABEL, VALUE_MIN, VALUE_MAX,
  HORIZON_MAX, TOP_MAX, ST, STATUS_TEXT,
  validToken, createSeries, appendValue
};
