"use strict";

const { BUILD_FIELD, KINDS, power, totalTroops } = require("./domain");

function medianOf(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileOf(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((ordered.length - 1) * percent / 100);
  return ordered[index];
}

function spreadOf(values) {
  if (values.length === 0) return [0, 0];
  const ordered = values.slice().sort((a, b) => a - b);
  return [ordered[ordered.length - 1], ordered[ordered.length - 1] - ordered[0]];
}

function formatState(kingdom) {
  return `STATE ${kingdom.name} status=${kingdom.status} gold=${kingdom.gold} wood=${kingdom.wood} ` +
    `stone=${kingdom.stone} farms=${kingdom.farms} mines=${kingdom.mines} barracks=${kingdom.barracks} ` +
    `walls=${kingdom.walls} spear=${kingdom.spear} archer=${kingdom.archer} knight=${kingdom.knight} ` +
    `troops=${totalTroops(kingdom)} power=${power(kingdom)} raids_won=${kingdom.raidsWon} raids_lost=${kingdom.raidsLost}`;
}

function formatSummary(registry, journal) {
  const totals = registry.tally();
  const powers = registry.all().map((kingdom) => power(kingdom));
  const count = totals.kingdoms;
  const meanPower = count === 0 ? 0 : Math.floor(totals.power / count);
  const [highest, width] = spreadOf(powers);
  return `SUMMARY kingdoms=${count} active=${totals.active} fallen=${totals.fallen} gold=${totals.gold} ` +
    `wood=${totals.wood} stone=${totals.stone} troops=${totals.troops} power=${totals.power} ` +
    `mean_power=${meanPower} median_power=${medianOf(powers)} p90_power=${percentileOf(powers, 90)} ` +
    `max_power=${highest} spread=${width} journal=${journal.depth()}`;
}

function buildingBreakdown(kingdom) {
  return KINDS.map((kind) => [kind, kingdom[BUILD_FIELD[kind]]]);
}

module.exports = { medianOf, percentileOf, spreadOf, formatState, formatSummary, buildingBreakdown };
