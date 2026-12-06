"use strict";

function summarize(state) {
  const rolls = state.rolls;
  let diceCount = 0;
  let total = 0;
  for (const roll of rolls) {
    diceCount += roll.faces.length;
    total += roll.total;
  }
  let mean = 0;
  if (diceCount > 0) {
    mean = Math.floor(total / diceCount);
  }
  const totals = rolls.map((roll) => roll.total).sort((a, b) => a - b);
  let median = 0;
  if (totals.length > 0) {
    median = totals[Math.floor((totals.length - 1) / 2)];
  }
  let best = 0;
  let worst = 0;
  if (rolls.length > 0) {
    best = totals[totals.length - 1];
    worst = totals[0];
  }
  return [rolls.length, diceCount, total, mean, median, best, worst];
}

function distribution(state) {
  const counts = {};
  for (const roll of state.rolls) {
    for (const face of roll.faces) {
      counts[face] = (counts[face] || 0) + 1;
    }
  }
  const parts = [];
  let face = 1;
  while (face <= state.sides) {
    if (counts[face] !== undefined) {
      parts.push(face + ":" + counts[face]);
    }
    face += 1;
  }
  return "DIST " + parts.join(" ");
}

function cmdStats(state) {
  const values = summarize(state);
  const head = "STATS rolls=" + values[0] + " dice=" + values[1] + " total=" + values[2];
  const tail = " mean=" + values[3] + " median=" + values[4] + " best=" + values[5] + " worst=" + values[6];
  return [head + tail, distribution(state)];
}

function cmdState(state) {
  const line = "STATE sides=" + state.sides + " dice=" + state.dice + " levels=" + state.levels;
  const rest = " seed=" + state.seed + " rolls=" + state.rolls.length + " next=" + state.nextId;
  const hist = " hist=" + state.history.length;
  return [line + rest + hist];
}

module.exports = { summarize, distribution, cmdStats, cmdState };
