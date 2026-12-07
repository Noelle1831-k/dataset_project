"use strict";
const { TokenError, parseInteger, parseText, parseChoice } = require("./lexer");

const STATUS_OPEN = "OPEN";
const STATUS_VOID = "VOID";
const STATUS_SETTLED = "SETTLED";
const STATUSES = [STATUS_OPEN, STATUS_VOID, STATUS_SETTLED];
const NUMERIC_FIELDS = {
  hr: ["homeRating", 0, 100], ar: ["awayRating", 0, 100],
  ho: ["oddsHome", 101, 1000], do: ["oddsDraw", 101, 1000],
  ao: ["oddsAway", 101, 1000],
};
const REQUIRED = ["id", "league", "home", "away", "hr", "ar", "ho", "do", "ao"];

function cloneMatch(match) {
  return Object.assign({}, match);
}

function buildMatch(tokens) {
  const keys = Object.keys(tokens);
  if (keys.length !== REQUIRED.length || keys.some((key) => !REQUIRED.includes(key))) {
    throw new TokenError("BAD_ARG");
  }
  const numeric = {};
  for (const [key, spec] of Object.entries(NUMERIC_FIELDS)) {
    numeric[spec[0]] = parseInteger(tokens[key], spec[1], spec[2]);
  }
  return Object.assign({
    matchId: parseText(tokens.id), league: parseText(tokens.league),
    home: parseText(tokens.home), away: parseText(tokens.away),
    status: STATUS_OPEN, revision: 1,
  }, numeric);
}

function applyFields(match, tokens) {
  if (Object.prototype.hasOwnProperty.call(tokens, "id")) {
    throw new TokenError("BAD_ARG");
  }
  const updated = cloneMatch(match);
  for (const [key, value] of Object.entries(tokens)) {
    if (Object.prototype.hasOwnProperty.call(NUMERIC_FIELDS, key)) {
      const spec = NUMERIC_FIELDS[key];
      updated[spec[0]] = parseInteger(value, spec[1], spec[2]);
    } else if (key === "league") {
      updated.league = parseText(value);
    } else if (key === "status") {
      updated.status = parseChoice(value, STATUSES);
    } else {
      throw new TokenError("BAD_ARG");
    }
  }
  updated.revision += 1;
  return updated;
}

function modelProbabilities(match) {
  const strength = match.homeRating - match.awayRating;
  const values = [5000 + strength * 35, 2600 - Math.abs(strength) * 10];
  values.push(10000 - values[0] - values[1]);
  const clamped = values.map((value) => Math.max(800, Math.min(7200, value)));
  const total = clamped.reduce((sum, value) => sum + value, 0);
  const normalised = clamped.map((value) => Math.floor((value * 10000) / total));
  normalised[2] += 10000 - normalised.reduce((sum, value) => sum + value, 0);
  return normalised;
}

function impliedProbability(odds) {
  return Math.floor(1000000 / odds);
}

function edges(match) {
  const probs = modelProbabilities(match);
  const prices = [match.oddsHome, match.oddsDraw, match.oddsAway];
  return probs.map((prob, index) => prob - impliedProbability(prices[index]));
}

function recommended(match) {
  const values = edges(match);
  let best = 0;
  for (const index of [1, 2]) {
    if (values[index] > values[best]) best = index;
  }
  return ["HOME", "DRAW", "AWAY"][best];
}

module.exports = {
  STATUS_OPEN, STATUS_VOID, STATUS_SETTLED, STATUSES, NUMERIC_FIELDS,
  cloneMatch, buildMatch, applyFields, modelProbabilities, impliedProbability,
  edges, recommended,
};
