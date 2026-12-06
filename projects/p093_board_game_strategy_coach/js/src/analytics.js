"use strict";

const { arity, parsePid } = require("./parser");
const { ACTIONS, scoreOf } = require("./store");
const { affordable } = require("./mutations");
const { ACTION_ORDER } = require("./ranking");

function projectDelta(action, amount) {
  if (action === "BUILD") {
    return 200 * amount;
  }
  if (action === "TRADE") {
    return 7 * amount;
  }
  if (action === "RECRUIT") {
    return 94 * amount;
  }
  if (action === "EXPAND") {
    return 487 * amount;
  }
  return 0;
}

function bestPlan(player, cap) {
  const candidates = [];
  for (const action of ACTION_ORDER) {
    let amount = Math.min(affordable(player, action), cap);
    if (amount < 0) {
      amount = 0;
    }
    candidates.push([action, amount, projectDelta(action, amount)]);
  }
  let best = candidates[0];
  for (const row of candidates) {
    if (row[2] > best[2]) {
      best = row;
    } else if (row[2] === best[2] && row[0] < best[0]) {
      best = row;
    }
  }
  return best;
}

function medianValue(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function cmdEval(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!arity(tokens, 2)) {
    return ["ERR ARGS"];
  }
  const pid = parsePid(tokens[1]);
  if (pid === null) {
    return ["ERR ARGS"];
  }
  const player = game.find(pid);
  if (player === null) {
    return ["ERR NO_PLAYER"];
  }
  const plan = bestPlan(player, 5);
  return [
    "EVAL " + pid + " " + String(scoreOf(player)) + " " +
      plan[0] + " " + String(plan[1]) + " " + String(plan[2]),
  ];
}

function cmdStats(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  const scores = [];
  let total = 0;
  for (const player of game.players) {
    const value = scoreOf(player);
    scores.push(value);
    total += value;
  }
  scores.sort((a, b) => a - b);
  const count = scores.length;
  const mean = count ? Math.floor(total / count) : 0;
  const median = medianValue(scores);
  const high = count ? scores[count - 1] : 0;
  const low = count ? scores[0] : 0;
  const lines = [
    "STATS " + String(count) + " " + String(total) + " " + String(mean) + " " +
      String(median) + " " + String(high) + " " + String(low),
  ];
  for (const action of ACTIONS) {
    lines.push("ACT " + action + " " + String(game.actionCounts[action]));
  }
  lines.push("OPS " + String(game.moves) + " " + String(game.undos) + " " + String(game.sets));
  return lines;
}

module.exports = { projectDelta, bestPlan, medianValue, cmdEval, cmdStats };
