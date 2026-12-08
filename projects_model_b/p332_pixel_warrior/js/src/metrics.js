"use strict";

function mean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count % 2 === 1) {
    return ordered[Math.floor(count / 2)];
  }
  return Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
}

function p90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let index = Math.floor((9 * count + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= count) {
    index = count - 1;
  }
  return ordered[index];
}

function hpProfile(registry) {
  const values = registry.alive().map((enemy) => enemy.hp);
  return { mean: mean(values), median: median(values), p90: p90(values) };
}

function renderReport(state, registry, ranked) {
  const profile = hpProfile(registry);
  const lines = [
    "REPORT score=" + state.score + " kills=" + state.kills + " turn=" + state.turn +
      " alive=" + registry.aliveCount() + " total=" + registry.size() +
      " weapon=" + state.weapon + " level=" + state.level,
    "STATS hp_mean=" + profile.mean + " hp_median=" + profile.median + " hp_p90=" + profile.p90,
  ];
  let rank = 1;
  for (const enemy of ranked) {
    lines.push("TOP rank=" + rank + " id=" + enemy.id + " dmg=" + enemy.damage);
    rank += 1;
  }
  return lines;
}

module.exports = { mean, median, p90, hpProfile, renderReport };
