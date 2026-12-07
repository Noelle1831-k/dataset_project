'use strict';

const { TIER_NAMES } = require('./domain');

function summarize(registry) {
  const quests = registry.quests();
  const scores = quests.map((quest) => quest.score()).sort((left, right) => left - right);
  const total = scores.reduce((accumulator, value) => accumulator + value, 0);
  const count = scores.length;
  const average = count === 0 ? 0 : Math.floor(total / count);
  const minimum = count === 0 ? 0 : scores[0];
  const maximum = count === 0 ? 0 : scores[count - 1];
  let median = 0;
  let p90 = 0;
  if (count > 0) {
    const rank = Math.max(1, Math.floor((9 * count + 9) / 10));
    p90 = scores[Math.min(count - 1, rank - 1)];
    if (count % 2 === 0) {
      median = Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
    } else {
      median = scores[Math.floor(count / 2)];
    }
  }
  const alerts = scores.filter((score) => score >= 4500).length;
  const outliers = scores.filter((score) => score > average * 2).length;
  return { count, avg: average, min: minimum, max: maximum, median, p90,
           alerts, outliers, tiers: registry.tierCounts() };
}

function formatReport(summary) {
  const tierText = summary.tiers
    .map((amount, index) => `${TIER_NAMES[index]}:${amount}`)
    .join(',');
  return `REPORT total=${summary.count} avg=${summary.avg} min=${summary.min} ` +
    `max=${summary.max} median=${summary.median} p90=${summary.p90} ` +
    `alerts=${summary.alerts} outliers=${summary.outliers} tiers=${tierText}`;
}

module.exports = { summarize, formatReport };
