"use strict";

function summarize(damages) {
  const stats = { count: 0, total: 0, mean: 0, median: 0, p90: 0, max: 0 };
  if (damages.length === 0) return stats;
  const ordered = damages.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of ordered) total += value;
  const count = ordered.length;
  stats.count = count;
  stats.total = total;
  stats.mean = Math.floor(total / count);
  stats.median = ordered[Math.floor((count - 1) / 2)];
  stats.p90 = ordered[Math.floor((9 * (count - 1)) / 10)];
  stats.max = ordered[count - 1];
  return stats;
}

function renderReport(registry, journal) {
  const stats = summarize(journal.damages);
  return "OK REPORT heroes=" + registry.heroCount()
    + " villains=" + registry.villainCount()
    + " strikes=" + stats.count
    + " damage=" + stats.total
    + " mean=" + stats.mean
    + " median=" + stats.median
    + " p90=" + stats.p90
    + " defeated=" + registry.defeatedCount();
}

function renderVillain(villain) {
  return "OK REPORT vid=" + villain.vid
    + " hp=" + villain.hp
    + " armor=" + villain.armor
    + " threat=" + villain.threat
    + " strikes=" + villain.strikes
    + " damage=" + villain.totalDamage
    + " defeated=" + (villain.hp === 0 ? 1 : 0);
}

function renderLeaderboard(heroes) {
  const lines = ["OK LEADERBOARD n=" + heroes.length];
  for (let i = 0; i < heroes.length; i += 1) {
    const hero = heroes[i];
    lines.push("RANK rank=" + (i + 1)
      + " hid=" + hero.hid
      + " name=" + hero.name
      + " damage=" + hero.totalDamage
      + " strikes=" + hero.strikes
      + " energy=" + hero.energy);
  }
  return lines;
}

module.exports = {
  summarize: summarize,
  renderReport: renderReport,
  renderVillain: renderVillain,
  renderLeaderboard: renderLeaderboard,
};
