"use strict";

/** Stateful command handlers for REGISTER / FEATURE / PREDICT / RESULT. */

const {
  ADVANTAGE_MAX, FORM_MAX, STATUS,
  applyPrediction, createMatch, outcomeOf, scoreAgainst,
} = require("./domain");
const {
  arityOk, boundedInteger, decodeSport, validId, validTeam,
} = require("./lexer");
const { formatPrediction, formatResult } = require("./metrics");

function ok(lines) {
  return { ok: true, lines };
}

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function handleRegister(registry, args) {
  /** Validate syntax, sport and labels, then insert the fixture. */
  if (!arityOk(args, 4)) {
    return fail("SYNTAX");
  }
  const mid = args[0];
  const home = args[2];
  const away = args[3];
  if (!validId(mid) || !validTeam(home) || !validTeam(away)) {
    return fail("SYNTAX");
  }
  const decoded = decodeSport(args[1]);
  if (decoded.code !== null) {
    return fail(decoded.code);
  }
  if (!registry.add(createMatch(mid, decoded.sport, home, away))) {
    return fail("DUPLICATE_ID");
  }
  return ok(["OK REGISTER " + mid]);
}

function handleFeature(registry, args) {
  /** Overwrite the four model inputs while the fixture is still open. */
  if (!arityOk(args, 5)) {
    return fail("SYNTAX");
  }
  const match = registry.get(args[0]);
  if (match === null) {
    return fail("NOT_FOUND");
  }
  if (match.status === STATUS.RESOLVED) {
    return fail("ALREADY_RESOLVED");
  }
  const limits = [[0, FORM_MAX], [0, FORM_MAX], [0, ADVANTAGE_MAX], [0, FORM_MAX]];
  const values = [];
  for (let i = 0; i < limits.length; i += 1) {
    const decoded = boundedInteger(args[i + 1], limits[i][0], limits[i][1]);
    if (!decoded.ok) {
      return fail(decoded.code);
    }
    values.push(decoded.value);
  }
  match.formHome = values[0];
  match.formAway = values[1];
  match.advantage = values[2];
  match.h2h = values[3];
  if (match.status !== STATUS.PENDING) {
    applyPrediction(match);
  }
  return ok(["OK FEATURE " + match.mid]);
}

function handlePredict(registry, args) {
  /** Recompute probabilities; allowed on PENDING and PREDICTED fixtures. */
  if (!arityOk(args, 1)) {
    return fail("SYNTAX");
  }
  const match = registry.get(args[0]);
  if (match === null) {
    return fail("NOT_FOUND");
  }
  if (match.status === STATUS.RESOLVED) {
    return fail("ALREADY_RESOLVED");
  }
  applyPrediction(match);
  return ok([formatPrediction(match)]);
}

function handleResult(registry, args) {
  /** Record final goals, score the prediction and close the fixture. */
  if (!arityOk(args, 3)) {
    return fail("SYNTAX");
  }
  const match = registry.get(args[0]);
  if (match === null) {
    return fail("NOT_FOUND");
  }
  if (match.status === STATUS.PENDING) {
    return fail("NOT_PREDICTED");
  }
  if (match.status === STATUS.RESOLVED) {
    return fail("ALREADY_RESOLVED");
  }
  const homeDecoded = boundedInteger(args[1], 0, 99);
  if (!homeDecoded.ok) {
    return fail(homeDecoded.code);
  }
  const awayDecoded = boundedInteger(args[2], 0, 99);
  if (!awayDecoded.ok) {
    return fail(awayDecoded.code);
  }
  match.goalsHome = homeDecoded.value;
  match.goalsAway = awayDecoded.value;
  match.outcome = outcomeOf(match.goalsHome, match.goalsAway);
  const scored = scoreAgainst(match, match.outcome);
  match.score = scored.score;
  match.hit = scored.hit;
  match.status = STATUS.RESOLVED;
  return ok([formatResult(match)]);
}

module.exports = { handleFeature, handlePredict, handleRegister, handleResult };
