"use strict";
const { compareText } = require("./registry");

function integerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[mid];
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function evaluateMetrics(registry, operations) {
  const counts = registry.counts();
  const ships = registry.allShips();
  const attacks = ships.map((ship) => ship.attack);
  let total = 0;
  for (const value of attacks) total += value;
  const mean = attacks.length ? Math.floor(total / attacks.length) : 0;
  const maximum = attacks.length ? Math.max(...attacks) : 0;
  let outliers = 0;
  for (const value of attacks) if (value > mean * 2) outliers += 1;
  const fleet = `FLEET ships=${ships.length} ready=${counts.ready} deployed=${counts.deployed} ` +
    `destroyed=${counts.destroyed} damaged=${counts.damaged} funds=${operations.funds} ` +
    `fuel=${operations.fuel} turn=${operations.turn}`;
  const stats = `STATS totalAttack=${total} meanAttack=${mean} medianAttack=${integerMedian(attacks)} ` +
    `maxAttack=${maximum} outliers=${outliers}`;
  const leaders = ships.slice().sort((a, b) => (b.attack - a.attack) || compareText(a.ident, b.ident)).slice(0, 3);
  const top = leaders.length ? leaders.map((ship) => `${ship.ident}:${ship.attack}`).join(" ") : "-";
  return { ok: true, lines: [fleet, stats, `TOP ${top}`] };
}

module.exports = { evaluateMetrics, integerMedian };
