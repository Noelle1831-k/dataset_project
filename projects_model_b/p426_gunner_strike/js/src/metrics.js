"use strict";

function median(values) {
  // Median with an integer lower-middle for even-sized collections.
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  // Nearest-rank percentile using non-negative integer arithmetic.
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((ordered.length * percent + 99) / 100) - 1;
  index = Math.max(0, Math.min(index, ordered.length - 1));
  return ordered[index];
}

function buildReport(state, registry, journal) {
  // Compose the deterministic multiline run report.
  if (!state.initialized) return { ok: false, code: "NOT_INIT", lines: [] };
  const hps = registry.roster().map((enemy) => enemy.hp);
  let bestBounty = 0;
  for (const enemy of registry.roster()) {
    if (enemy.bounty > bestBounty) bestBounty = enemy.bounty;
  }
  const meanHp = hps.length === 0 ? 0 : Math.floor(hps.reduce((sum, hp) => sum + hp, 0) / hps.length);
  const lines = [
    "OK REPORT",
    `RUN turns=${state.turn} kills=${state.kills} moves=${state.moves} upgrades=${state.upgrades} rollbacks=${journal.rollbackCount()} depth=${journal.depth()}`,
    `COMBAT hp=${state.hp}/${state.maxHp} ammo=${state.ammo} score=${state.score} damage=${state.damageDealt} upgrades=${state.damageLevel}/${state.armorLevel}/${state.magLevel}`,
    `ENEMIES total=${registry.count()} alive=${registry.count("alive")} dead=${registry.count("dead")} hp_sum=${registry.hpTotal()} hp_mean=${meanHp} hp_median=${median(hps)} hp_p90=${percentile(hps, 90)}`,
    `SCORE value=${state.score} best_bounty=${bestBounty}`,
  ];
  return { ok: true, code: "", lines };
}

module.exports = { buildReport, median, percentile };
