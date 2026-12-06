"use strict";

const store = require("./store");
const query = require("./query");

const PLAN_STEPS = [-3, -2, -1, 1, 2, 3];

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function candidate(state, player, step) {
  const cost = Math.abs(step) * 2;
  if (cost > player.res) {
    return null;
  }
  const raw = player.pos + step;
  const target = clamp(raw, 0, state.n - 1);
  let score = query.cellAt(state, target) * 10 - cost * 3;
  if (target === state.n - 1) {
    score += 6;
  }
  if (target !== raw) {
    score -= 4;
  }
  return { score: score, target: target };
}

function better(step, score, bestStep, bestScore) {
  if (bestStep === null) {
    return true;
  }
  if (score !== bestScore) {
    return score > bestScore;
  }
  if (Math.abs(step) !== Math.abs(bestStep)) {
    return Math.abs(step) < Math.abs(bestStep);
  }
  return step < bestStep;
}

function bestMove(state, player) {
  let bestStep = null;
  let bestScore = 0;
  for (let index = 0; index < PLAN_STEPS.length; index += 1) {
    const step = PLAN_STEPS[index];
    const scored = candidate(state, player, step);
    if (scored === null) {
      continue;
    }
    if (better(step, scored.score, bestStep, bestScore)) {
      bestStep = step;
      bestScore = scored.score;
    }
  }
  return { step: bestStep, score: bestScore };
}

function cmdEval(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const ids = store.sortedIds(state);
  if (ids.length === 0) {
    return ["EVAL NONE"];
  }
  const lines = [];
  for (let index = 0; index < ids.length; index += 1) {
    const player = state.players.get(ids[index]);
    const plan = bestMove(state, player);
    if (plan.step === null) {
      lines.push("BEST " + ids[index] + " NONE 0");
    } else {
      lines.push("BEST " + ids[index] + " " + plan.step + " " + plan.score);
    }
  }
  return lines;
}

function rankCompare(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.res !== right.res) {
    return right.res - left.res;
  }
  return store.compareIds(left.id, right.id);
}

function rankedPlayers(state) {
  const rows = query.activePlayers(state);
  rows.sort(rankCompare);
  return rows;
}

function cmdRank(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const rows = rankedPlayers(state);
  if (rows.length === 0) {
    return ["RANK NONE"];
  }
  const lines = [];
  for (let index = 0; index < rows.length; index += 1) {
    const player = rows[index];
    lines.push("RANK " + player.id + " " + player.score + " " + player.res);
  }
  return lines;
}

module.exports = { PLAN_STEPS, candidate, better, bestMove, cmdEval, rankCompare, rankedPlayers, cmdRank };
