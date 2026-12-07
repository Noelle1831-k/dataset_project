const { topLine } = require("./ranking");

function totals(state) {
  let built = state.items.length;
  let active = 0;
  let levelSum = 0;
  let workers = 0;
  for (let i = 0; i < state.items.length; i += 1) {
    const it = state.items[i];
    if (!it.active) {
      continue;
    }
    active += 1;
    levelSum += it.level;
    workers += it.workers;
  }
  return { built, active, levelSum, workers };
}

function meanLevel(state) {
  const total = totals(state);
  if (total.active === 0) {
    return 0;
  }
  return Math.floor(total.levelSum / total.active);
}

function statsLines(state) {
  const total = totals(state);
  const lines = [];
  lines.push("TURN " + state.turn);
  lines.push("GOLD " + state.gold);
  lines.push("FOOD " + state.food);
  lines.push("FAITH " + state.faith);
  lines.push("BUILT " + total.built);
  lines.push("ACTIVE " + total.active);
  lines.push("LEVELSUM " + total.levelSum);
  lines.push("WORKERS " + total.workers);
  lines.push(topLine(state));
  lines.push("FAMINE " + state.famine);
  lines.push("END");
  return lines;
}

module.exports = { totals, meanLevel, statsLines };
