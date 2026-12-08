"use strict";

function meanScore(quests) {
  if (quests.length === 0) return 0;
  let total = 0;
  for (const quest of quests) total += quest.score();
  return Math.floor(total / quests.length);
}

function medianScore(quests) {
  if (quests.length === 0) return 0;
  const values = quests.map((quest) => quest.score()).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) return values[middle];
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentileScore(quests, pct) {
  if (quests.length === 0) return 0;
  const values = quests.map((quest) => quest.score()).sort((a, b) => a - b);
  const index = Math.floor((values.length * pct + 99) / 100) - 1;
  const clamped = Math.max(0, Math.min(index, values.length - 1));
  return values[clamped];
}

function summary(quests) {
  return {
    count: quests.length,
    mean: meanScore(quests),
    median: medianScore(quests),
    p90: percentileScore(quests, 90),
  };
}

function renderQuests(quests, label) {
  const lines = [`${label} count=${quests.length}`];
  for (const quest of quests) lines.push(quest.line());
  return lines;
}

function renderLeaderboard(rows) {
  const stats = summary(rows);
  if (stats.count === 0) return ["ERR EMPTY"];
  const lines = [`LEADERBOARD count=${stats.count} mean=${stats.mean} median=${stats.median} p90=${stats.p90}`];
  rows.forEach((quest, index) => {
    lines.push(`RANK ${index + 1} id=${quest.qid()} score=${quest.score()} band=${quest.band()}`);
  });
  return lines;
}

function renderBandTable(quests) {
  const table = { easy: 0, moderate: 0, hard: 0, brutal: 0 };
  for (const quest of quests) table[quest.band()] += 1;
  return table;
}

module.exports = { meanScore, medianScore, percentileScore, summary, renderQuests, renderLeaderboard, renderBandTable };
