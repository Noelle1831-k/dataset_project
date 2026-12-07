"use strict";

const { powerOf } = require("./domain");

function meanOf(values) {
  if (!values.length) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[mid];
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function dominanceBp(owned, total) {
  if (total <= 0) return 0;
  return Math.floor(owned * 10000 / total);
}

function renderTerritory(territory) {
  return `OK INSPECT id=${territory.tid} name=${territory.name} terrain=${territory.terrain}`
    + ` owner=${territory.owner} troops=${territory.troops} fort=${territory.fort}`
    + ` resource=${territory.resource} power=${powerOf(territory)}`;
}

function renderReport(registry, gold, turn, faction) {
  const owned = registry.owned();
  const troops = owned.map((territory) => territory.troops);
  const total = registry.counters().count;
  const ordered = owned.slice().sort((a, b) => powerOf(b) - powerOf(a)
    || (a.tid < b.tid ? -1 : a.tid > b.tid ? 1 : 0));
  const top = ordered.length ? `${ordered[0].tid}:${powerOf(ordered[0])}` : "-";
  const troopTotal = troops.reduce((total, value) => total + value, 0);
  return `OK REPORT faction=${faction} owned=${owned.length} total=${total}`
    + ` dominance_bp=${dominanceBp(owned.length, total)} gold=${gold}`
    + ` turn=${turn} troops=${troopTotal} income=${registry.income()}`
    + ` mean_troops=${meanOf(troops)} median_troops=${medianOf(troops)} top=${top}`;
}

function renderFilter(items) {
  if (!items.length) return "OK FILTER count=0 ids=-";
  return `OK FILTER count=${items.length} ids=${items.map((t) => t.tid).join(",")}`;
}

function renderBoard(k, items) {
  if (!items.length) return `OK LEADERBOARD k=${k} entries=-`;
  return `OK LEADERBOARD k=${k} entries=${items.map((t) => `${t.tid}:${powerOf(t)}`).join(",")}`;
}

module.exports = {
  meanOf, medianOf, dominanceBp, renderTerritory, renderReport, renderFilter, renderBoard,
};
