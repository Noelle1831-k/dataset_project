"use strict";

const domain = require("./domain");

const VERDICT_FAIL_AT = 5000;
const VERDICT_REVIEW_AT = 2000;

function evaluateMetrics(devices) {
  let total = 0;
  let blocked = 0;
  let threats = 0;
  const risks = [];
  for (let i = 0; i < devices.length; i += 1) {
    const device = devices[i];
    total += device.risk;
    blocked += device.blocked;
    threats += device.threats;
    risks.push(device.risk);
  }
  risks.sort((left, right) => left - right);
  const count = devices.length;
  const summary = {
    count,
    blocked,
    threats,
    mean: count === 0 ? 0 : Math.floor(total / count),
    median: count === 0 ? 0 : risks[Math.floor((count - 1) / 2)],
    max: count === 0 ? 0 : risks[count - 1],
    p90: count === 0 ? 0 : risks[Math.floor(((count - 1) * 90) / 100)],
  };
  return summary;
}

function scanProfile(device, depth) {
  const exposure = Math.floor((device.risk * depth) / 3);
  const coverage = domain.clamp(100 - depth * 20 - device.threats * 5, 0, 100);
  let verdict = "PASS";
  if (exposure >= VERDICT_FAIL_AT) {
    verdict = "FAIL";
  } else if (exposure >= VERDICT_REVIEW_AT) {
    verdict = "REVIEW";
  }
  return { exposure, coverage, verdict };
}

function renderReport(summary) {
  if (summary.count === 0) {
    return ["REPORT EMPTY"];
  }
  return [
    `REPORT count=${summary.count} blocked=${summary.blocked} threats=${summary.threats}`,
    `REPORT mean=${summary.mean} median=${summary.median} max=${summary.max} p90=${summary.p90}`,
  ];
}

module.exports = { evaluateMetrics, scanProfile, renderReport };
