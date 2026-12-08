"use strict";

const { floorDiv } = require("./lexer");

function territoryFields(territory) {
  return `id=${territory.tid} owner=${territory.owner} terrain=${territory.terrain} `
    + `income=${territory.income} troops=${territory.troops} `
    + `defense=${territory.defense} fort=${territory.fort} `
    + `develop=${territory.develop} gold=${territory.gold}`;
}

function renderInspect(territory) {
  return "TERRITORY " + territoryFields(territory);
}

function renderFilter(rows) {
  const lines = [`OK REPORT mode=filter count=${rows.length}`];
  for (const territory of rows) {
    lines.push("T " + territoryFields(territory));
  }
  return lines;
}

function renderLeaderboard(rows) {
  const lines = [`OK REPORT mode=leaderboard count=${rows.length}`];
  for (const row of rows) {
    lines.push(`R owner=${row.owner} territories=${row.territories} `
      + `troops=${row.troops} income=${row.income} gold=${row.gold} `
      + `score=${row.score}`);
  }
  return lines;
}

function statistics(items) {
  const incomes = items.map((item) => item.income).sort((left, right) => left - right);
  const count = incomes.length;
  if (count === 0) {
    return {
      count: 0, total: 0, mean: 0, median: 0, p90: 0, minimum: 0, maximum: 0,
    };
  }
  let total = 0;
  for (const income of incomes) {
    total += income;
  }
  const mean = floorDiv(total, count);
  const middle = floorDiv(count, 2);
  const median = count % 2 === 1
    ? incomes[middle]
    : floorDiv(incomes[middle - 1] + incomes[middle], 2);
  const rank = floorDiv(90 * count + 99, 100) - 1;
  const p90 = incomes[Math.max(0, Math.min(count - 1, rank))];
  return {
    count, total, mean, median, p90,
    minimum: incomes[0], maximum: incomes[count - 1],
  };
}

function renderStats(items, ownerCount) {
  const stats = statistics(items);
  let troops = 0;
  let gold = 0;
  for (const item of items) {
    troops += item.troops;
    gold += item.gold;
  }
  return `OK REPORT mode=stats territories=${stats.count} owners=${ownerCount} `
    + `total_troops=${troops} total_income=${stats.total} total_gold=${gold} `
    + `mean_income=${stats.mean} median_income=${stats.median} `
    + `p90_income=${stats.p90} min_income=${stats.minimum} `
    + `max_income=${stats.maximum}`;
}

module.exports = {
  territoryFields,
  renderInspect,
  renderFilter,
  renderLeaderboard,
  statistics,
  renderStats,
};
