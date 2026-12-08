"use strict";
// Integer rollups and canonical single-line entity renderers.

function meanValue(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function percentile(values, numerator, denominator) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor(((ordered.length - 1) * numerator) / denominator);
  return ordered[index];
}

function medianValue(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summaryLine(registry) {
  const snipers = registry.sniperList();
  const skills = snipers.map((sniper) => sniper.skill);
  const { cleared, failed } = registry.tally();
  const attempts = cleared + failed;
  const successPct = attempts > 0 ? Math.floor((cleared * 100) / attempts) : 0;
  const elite = snipers.filter((sniper) => sniper.skill >= 80).length;
  return `REPORT budget=${registry.budget()} snipers=${snipers.length} ` +
    `missions=${registry.missionCount()} cleared=${cleared} failed=${failed} ` +
    `mean_skill=${meanValue(skills)} median_skill=${medianValue(skills)} ` +
    `p90_skill=${percentile(skills, 9, 10)} elite=${elite} success_pct=${successPct}`;
}

function renderSniper(sniper) {
  return `SNIPER id=${sniper.id} skill=${sniper.skill} stealth=${sniper.stealth} ` +
    `weapon=${sniper.weapon} status=${sniper.status} cleared=${sniper.cleared}`;
}

function renderMission(mission) {
  const paired = mission.sniper === null ? "-" : mission.sniper;
  return `MISSION id=${mission.id} threat=${mission.threat} ` +
    `difficulty=${mission.difficulty} reward=${mission.reward} ` +
    `status=${mission.status} sniper=${paired}`;
}

module.exports = {
  meanValue, percentile, medianValue, summaryLine, renderSniper, renderMission,
};
