"use strict";

const domain = require("./domain");

function ownedRows(state) {
  return domain.WORLD.filter((row) => state.owned.includes(row[0]));
}

function evaluateMetrics(rows) {
  const count = rows.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0, outliers: 0 };
  }
  const values = rows.map((row) => row[2]).sort((left, right) => left - right);
  let total = 0;
  for (const value of values) total += value;
  const mean = Math.floor(total / count);
  const median = values[Math.floor((count - 1) / 2)];
  const p90 = values[Math.floor(((count - 1) * 9) / 10)];
  let outliers = 0;
  for (const value of values) {
    if (value > 2 * mean) outliers += 1;
  }
  return { count, total, mean, median, p90, outliers };
}

function resolveTopIncome(rows) {
  let bestId = 0;
  let bestIncome = 0;
  const ordered = rows.slice().sort((left, right) => left[0] - right[0]);
  for (const row of ordered) {
    if (bestId === 0 || row[3] > bestIncome) {
      bestId = row[0];
      bestIncome = row[3];
    }
  }
  return bestId;
}

function renderReport(state) {
  const rows = ownedRows(state);
  const stats = evaluateMetrics(rows);
  const topId = resolveTopIncome(rows);
  const totalIncome = rows.reduce((sum, row) => sum + row[3], 0);
  return [
    "REPORT turn=" + state.turn + " gold=" + state.gold + " food=" + state.food
      + " wood=" + state.wood + " pop=" + state.pop + " land=" + state.land
      + " troops=" + domain.troopTotal(state) + " owned=" + rows.length
      + " score=" + domain.scoreOf(state),
    "REPORT ARMY inf=" + state.inf + " arc=" + state.arc + " cav=" + state.cav
      + " cap=" + domain.armyCapacity(state),
    "REPORT BUILD farm=" + state.farm + " market=" + state.market
      + " lumber=" + state.lumber + " barracks=" + state.barracks,
    "REPORT METRIC count=" + stats.count + " total_income=" + totalIncome
      + " mean_def=" + stats.mean + " median_def=" + stats.median
      + " p90_def=" + stats.p90 + " outliers=" + stats.outliers
      + " top_id=" + topId,
    "REPORT OPS wins=" + state.wins + " losses=" + state.losses
      + " marches=" + state.marches + " develops=" + state.develops
      + " steps=" + state.steps + " undos=" + state.undos,
  ];
}

module.exports = { ownedRows, evaluateMetrics, resolveTopIncome, renderReport };
