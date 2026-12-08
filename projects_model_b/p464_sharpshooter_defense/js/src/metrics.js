"use strict";

function scoreRows(registry) {
  const scores = [];
  for (const sniper of registry.snipers.values()) {
    scores.push(sniper.score);
  }
  scores.sort(function ascending(left, right) {
    return left - right;
  });
  return scores;
}

function medianValue(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentile90(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const rank = Math.floor((90 * count + 99) / 100);
  return values[rank - 1];
}

function buildSummary(registry) {
  const scores = scoreRows(registry);
  let total = 0;
  let shots = 0;
  let kills = 0;
  for (const value of scores) {
    total += value;
  }
  for (const sniper of registry.snipers.values()) {
    shots += sniper.shots;
    kills += sniper.kills;
  }
  const mean = scores.length > 0 ? Math.floor(total / scores.length) : 0;
  let outliers = 0;
  for (const value of scores) {
    if (value > 2 * mean) {
      outliers += 1;
    }
  }
  return {
    base_hp: registry.baseHp,
    ticks: registry.ticks,
    snipers: registry.snipers.size,
    enemies_active: registry.activeEnemies().length,
    eliminated: registry.eliminated,
    breached: registry.breached,
    shots: shots,
    kills: kills,
    mean_score: mean,
    median_score: medianValue(scores),
    p90_score: percentile90(scores),
    outliers: outliers
  };
}

const SUMMARY_ORDER = ["base_hp", "ticks", "snipers", "enemies_active",
  "eliminated", "breached", "shots", "kills", "mean_score", "median_score",
  "p90_score", "outliers"];

function formatSummary(fields) {
  const parts = [];
  for (const key of SUMMARY_ORDER) {
    parts.push(`${key}=${fields[key]}`);
  }
  return `REPORT SUMMARY ${parts.join(" ")}`;
}

function formatSniperRows(rows) {
  const parts = [];
  for (const row of rows) {
    parts.push(`S:${row.ident}:${row.lane}:${row.score}:${row.kills}:${row.ammo}`);
  }
  return `entries=[${parts.join(",")}]`;
}

function formatEnemyRows(rows) {
  const parts = [];
  for (const row of rows) {
    parts.push(`E:${row.ident}:${row.lane}:${row.hp}:${row.progress}`);
  }
  return `entries=[${parts.join(",")}]`;
}

function formatRank(rows) {
  const parts = [];
  for (const row of rows) {
    parts.push(`${row.ident}:${row.score}:${row.kills}`);
  }
  return `entries=[${parts.join(",")}]`;
}

module.exports = { buildSummary, formatSummary, formatSniperRows,
  formatEnemyRows, formatRank, medianValue, percentile90 };
