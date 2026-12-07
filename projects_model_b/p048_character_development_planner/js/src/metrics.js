"use strict";

const domain = require("./domain");
const lex = require("./lexer");

const REPORT_KEYS = ["ID"];

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianOf(ordered) {
  if (ordered.length === 0) {
    return 0;
  }
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileOf(ordered, pct) {
  if (ordered.length === 0) {
    return 0;
  }
  return ordered[Math.floor(((ordered.length - 1) * pct) / 100)];
}

function outlierCount(values, mean) {
  let total = 0;
  for (const value of values) {
    if (value * 100 > mean * 200) {
      total += 1;
    }
  }
  return total;
}

function summarize(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const mean = meanOf(ordered);
  return {
    count: ordered.length,
    mean,
    median: medianOf(ordered),
    p90: percentileOf(ordered, 90),
    min: ordered.length === 0 ? 0 : ordered[0],
    max: ordered.length === 0 ? 0 : ordered[ordered.length - 1],
    outliers: outlierCount(ordered, mean),
  };
}

function renderFilter(result) {
  const lines = [`OK FILTER n=${result.rows.length}`];
  for (const hero of result.rows) {
    lines.push(
      `ROW id=${hero.cid} name=${hero.name} role=${hero.role} ` +
        `lvl=${hero.lvl} power=${hero.power()}`
    );
  }
  return lines;
}

function renderLeaderboard(result) {
  const lines = [`OK LEADERBOARD metric=${result.metric} n=${result.ranked.length}`];
  let place = 1;
  for (const entry of result.ranked) {
    lines.push(`RANK r=${place} id=${entry.id} value=${entry.value}`);
    place += 1;
  }
  return lines;
}

function renderCharacter(hero) {
  const bonus = hero.lvl * 5 + Math.floor(hero.xp / 100);
  const weighted = hero.power() - bonus;
  return [
    `OK REPORT id=${hero.cid}`,
    `CHAR name=${hero.name} role=${hero.role} lvl=${hero.lvl} xp=${hero.xp} ` +
      `attr=${hero.attr} skill=${hero.skill} pool=${hero.pool}`,
    `POWER total=${hero.power()} weighted=${weighted} bonus=${bonus} ` +
      `tier=${domain.tierOf(hero.power())}`,
  ];
}

function renderRoster(registry) {
  const heroes = registry.ordered();
  const stats = summarize(heroes.map((hero) => hero.power()));
  const lines = [
    `OK REPORT count=${heroes.length} mutations=${registry.mutationCount()}`,
    `STAT count=${stats.count} mean=${stats.mean} median=${stats.median} ` +
      `p90=${stats.p90} min=${stats.min} max=${stats.max} ` +
      `outliers=${stats.outliers}`,
  ];
  for (const role of registry.rolesPresent()) {
    const members = registry.membersOf(role);
    let powerSum = 0;
    for (const hero of members) {
      powerSum += hero.power();
    }
    lines.push(`ROLE role=${role} n=${members.length} power_sum=${powerSum}`);
  }
  return lines;
}

function renderReport(registry, fields) {
  lex.requireKeys(fields, REPORT_KEYS);
  if (Object.prototype.hasOwnProperty.call(fields, "ID")) {
    const cid = lex.readWord(fields, "ID", 1, 8);
    return renderCharacter(registry.get(cid));
  }
  return renderRoster(registry);
}

module.exports = {
  meanOf,
  medianOf,
  percentileOf,
  outlierCount,
  summarize,
  renderFilter,
  renderLeaderboard,
  renderReport,
};
