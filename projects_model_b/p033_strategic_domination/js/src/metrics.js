"use strict";
const { scoreOf, statusOf } = require("./domain");
function renderRow(item) {
  return `ROW id=${item.tid} faction=${item.faction} terrain=${item.terrain} troops=${item.troops} supply=${item.supply} intel=${item.intel} score=${scoreOf(item)} status=${statusOf(item)}`;
}
function renderTerritory(item) {
  return `TERRITORY id=${item.tid} faction=${item.faction} terrain=${item.terrain} troops=${item.troops} supply=${item.supply} intel=${item.intel} score=${scoreOf(item)} status=${statusOf(item)}`;
}
function renderRank(position, item) {
  return `RANK pos=${position} id=${item.tid} faction=${item.faction} score=${scoreOf(item)}`;
}
function statsLine(items) {
  const count = items.length;
  if (count === 0) return "STATS count=0 factions=0 total_troops=0 total_supply=0 total_intel=0 avg_score=0 median_score=0 p90_score=0 top_faction=none";
  const scores = items.map(scoreOf).sort((a, b) => a - b);
  const totalTroops = items.reduce((sum, item) => sum + item.troops, 0);
  const totalSupply = items.reduce((sum, item) => sum + item.supply, 0);
  const totalIntel = items.reduce((sum, item) => sum + item.intel, 0);
  const totalScore = scores.reduce((sum, value) => sum + value, 0);
  const avg = Math.floor(totalScore / count);
  const median = scores[Math.floor((count - 1) / 2)];
  const p90 = scores[Math.floor(((count - 1) * 9) / 10)];
  const totals = Object.create(null);
  items.forEach((item) => { totals[item.faction] = (totals[item.faction] || 0) + scoreOf(item); });
  const names = Object.keys(totals).sort((a, b) => (totals[b] - totals[a]) ||
    (a < b ? -1 : (a > b ? 1 : 0)));
  return `STATS count=${count} factions=${names.length} total_troops=${totalTroops} total_supply=${totalSupply} total_intel=${totalIntel} avg_score=${avg} median_score=${median} p90_score=${p90} top_faction=${names[0]}`;
}
module.exports = { renderRow, renderTerritory, renderRank, statsLine };
