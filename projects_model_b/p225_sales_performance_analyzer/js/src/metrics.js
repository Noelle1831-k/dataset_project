'use strict';

// Statistical rollups and canonical output renderers.

function formatDeal(deal) {
  return 'DEAL id=' + deal.dealId +
    ' rep=' + deal.rep +
    ' region=' + deal.region +
    ' amount=' + deal.amount +
    ' units=' + deal.units +
    ' status=' + deal.status;
}

function amountsOf(registry, status) {
  const values = [];
  for (const deal of registry.all()) {
    if (deal.status === status) {
      values.push(deal.amount);
    }
  }
  return values;
}

function medianOf(ordered) {
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return ordered[(count - 1) / 2];
  }
  return Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
}

function percentile(ordered, pct) {
  if (ordered.length === 0) {
    return 0;
  }
  return ordered[Math.floor(((ordered.length - 1) * pct) / 100)];
}

function computeReport(registry) {
  const total = registry.size();
  const openCount = registry.countStatus('OPEN');
  const closedCount = registry.countStatus('CLOSED');
  const refundedCount = registry.countStatus('REFUNDED');
  const ordered = amountsOf(registry, 'CLOSED').slice().sort((a, b) => a - b);
  const revenue = registry.revenue;
  const units = registry.units;
  let mean = 0;
  let median = 0;
  let p90 = 0;
  let peak = 0;
  let threshold = 0;
  let outliers = 0;
  if (closedCount > 0 && ordered.length > 0) {
    mean = Math.floor(revenue / closedCount);
    median = medianOf(ordered);
    p90 = percentile(ordered, 90);
    peak = ordered[ordered.length - 1];
    threshold = 3 * mean;
    for (const value of ordered) {
      if (value > threshold) {
        outliers += 1;
      }
    }
  }
  return [
    'REPORT deals=' + total + ' open=' + openCount + ' closed=' + closedCount + ' refunded=' + refundedCount,
    'REVENUE cents=' + revenue + ' units=' + units,
    'AMOUNT mean=' + mean + ' median=' + median + ' p90=' + p90 + ' max=' + peak,
    'OUTLIERS count=' + outliers + ' threshold=' + threshold,
  ];
}

function renderLeaderboard(rows) {
  const lines = ['LEADERBOARD ' + rows.length];
  let position = 0;
  while (position < rows.length) {
    const row = rows[position];
    position += 1;
    lines.push('RANK ' + position + ' rep=' + row.rep + ' revenue=' + row.revenue + ' deals=' + row.deals);
  }
  return lines;
}

function renderSelection(deals) {
  const lines = ['COUNT ' + deals.length];
  deals.forEach((deal) => lines.push(formatDeal(deal)));
  return lines;
}

module.exports = { formatDeal, amountsOf, medianOf, percentile, computeReport, renderLeaderboard, renderSelection };
