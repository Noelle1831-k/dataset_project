"use strict";

const { ACTIVE, NEUTRALIZED, EVADED } = require("./domain");

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function nearestRankP90(values) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function topBy(targets, field) {
  if (targets.length === 0) return null;
  let best = targets[0];
  for (const target of targets) {
    if (target[field] > best[field] || (target[field] === best[field] && target.id < best.id)) best = target;
  }
  return best;
}

function computeMetrics(targets, journalDepth) {
  const total = targets.length;
  const threats = targets.map((target) => target.threat);
  const bounties = targets.map((target) => target.bounty);
  const active = targets.filter((target) => target.status === ACTIVE).length;
  const neutralized = targets.filter((target) => target.status === NEUTRALIZED).length;
  const evaded = targets.filter((target) => target.status === EVADED).length;
  const threatTop = topBy(targets, "threat");
  const bountyTop = topBy(targets, "bounty");
  return {
    total,
    active,
    neutralized,
    evaded,
    avg_threat: total === 0 ? 0 : Math.floor(threats.reduce((sum, value) => sum + value, 0) / total),
    median_threat: lowerMedian(threats),
    p90_threat: nearestRankP90(threats),
    avg_bounty: total === 0 ? 0 : Math.floor(bounties.reduce((sum, value) => sum + value, 0) / total),
    outliers: threats.filter((value) => value >= 800).length,
    top_threat: threatTop === null ? "-" : `${threatTop.id}:${threatTop.threat}`,
    top_bounty: bountyTop === null ? "-" : `${bountyTop.id}:${bountyTop.bounty}`,
    journal: journalDepth,
  };
}

function formatReport(stats) {
  return `REPORT total=${stats.total} active=${stats.active} neutralized=${stats.neutralized} evaded=${stats.evaded} ` +
    `avg_threat=${stats.avg_threat} median_threat=${stats.median_threat} p90_threat=${stats.p90_threat} ` +
    `avg_bounty=${stats.avg_bounty} outliers=${stats.outliers} top_threat=${stats.top_threat} ` +
    `top_bounty=${stats.top_bounty} journal=${stats.journal}`;
}

function runReport(targets, journalDepth) {
  return [formatReport(computeMetrics(targets, journalDepth))];
}

module.exports = { lowerMedian, nearestRankP90, topBy, computeMetrics, formatReport, runReport };
