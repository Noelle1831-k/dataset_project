"use strict";

/** Match entity shape, lifecycle status values and the integer prediction model. */

const BASIS = 10000;
const DRAW_WEIGHT = 1200;
const FORM_MAX = 1000;
const ADVANTAGE_MAX = 500;
const STATUS = { PENDING: "PENDING", PREDICTED: "PREDICTED", RESOLVED: "RESOLVED" };
const PICK_ORDER = ["HOME", "DRAW", "AWAY"];

function createMatch(mid, sport, home, away) {
  /** Entity builder: a pending fixture with zeroed statistical inputs. */
  return {
    mid, sport, home, away,
    formHome: 0, formAway: 0, advantage: 0, h2h: 0,
    status: STATUS.PENDING,
    pHome: 0, pDraw: 0, pAway: 0,
    pick: "", confidence: 0,
    goalsHome: 0, goalsAway: 0,
    outcome: "", score: 0, hit: 0,
  };
}

function computeProbabilities(match) {
  /** Pure integer model returning {home, draw, away, pick, confidence}. */
  const homeStrength = match.formHome * 2 + match.advantage + match.h2h;
  const awayStrength = match.formAway * 2 + (FORM_MAX - match.h2h);
  const total = homeStrength + awayStrength + DRAW_WEIGHT;
  const home = Math.floor((homeStrength * BASIS) / total);
  const away = Math.floor((awayStrength * BASIS) / total);
  const draw = BASIS - home - away;
  const values = { HOME: home, DRAW: draw, AWAY: away };
  let pick = PICK_ORDER[0];
  let confidence = values[pick];
  for (let i = 1; i < PICK_ORDER.length; i += 1) {
    const name = PICK_ORDER[i];
    if (values[name] > confidence) {
      pick = name;
      confidence = values[name];
    }
  }
  return { home, draw, away, pick, confidence };
}

function applyPrediction(match) {
  /** Stamp the model result onto the entity and flip it to PREDICTED. */
  const result = computeProbabilities(match);
  match.pHome = result.home;
  match.pDraw = result.draw;
  match.pAway = result.away;
  match.pick = result.pick;
  match.confidence = result.confidence;
  match.status = STATUS.PREDICTED;
  return match;
}

function outcomeOf(goalsHome, goalsAway) {
  /** Convert a final score into HOME / DRAW / AWAY. */
  if (goalsHome > goalsAway) {
    return "HOME";
  }
  if (goalsHome < goalsAway) {
    return "AWAY";
  }
  return "DRAW";
}

function scoreAgainst(match, outcome) {
  /** Integer accuracy score (0..10000) plus the 0/1 hit flag. */
  const actual = { HOME: 0, DRAW: 0, AWAY: 0 };
  actual[outcome] = BASIS;
  const distance = Math.abs(match.pHome - actual.HOME)
    + Math.abs(match.pDraw - actual.DRAW)
    + Math.abs(match.pAway - actual.AWAY);
  return { score: BASIS - Math.floor(distance / 2), hit: match.pick === outcome ? 1 : 0 };
}

function cloneMatch(match) {
  /** Shallow value copy: every field is a primitive, so snapshots never alias. */
  return Object.assign({}, match);
}

function isConsistent(match) {
  /** Invariant guard used by diagnostics: ranges hold and triples sum to BASIS. */
  if (match.formHome < 0 || match.formHome > FORM_MAX) {
    return false;
  }
  if (match.formAway < 0 || match.formAway > FORM_MAX) {
    return false;
  }
  if (match.advantage < 0 || match.advantage > ADVANTAGE_MAX) {
    return false;
  }
  if (match.h2h < 0 || match.h2h > FORM_MAX) {
    return false;
  }
  if (match.status === STATUS.PENDING) {
    return true;
  }
  return match.pHome + match.pDraw + match.pAway === BASIS;
}

module.exports = {
  ADVANTAGE_MAX,
  BASIS,
  DRAW_WEIGHT,
  FORM_MAX,
  STATUS,
  applyPrediction,
  cloneMatch,
  computeProbabilities,
  createMatch,
  isConsistent,
  outcomeOf,
  scoreAgainst,
};
