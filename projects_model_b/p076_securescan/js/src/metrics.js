"use strict";

const { CATEGORY_WEIGHTS, autoQuarantine, severity, threatIndex } =
  require("./domain");
const { validId } = require("./lexer");

function median(sortedRisks) {
  const size = sortedRisks.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return sortedRisks[middle];
  }
  return Math.floor((sortedRisks[middle - 1] + sortedRisks[middle]) / 2);
}

function percentile90(sortedRisks) {
  const size = sortedRisks.length;
  if (size === 0) {
    return 0;
  }
  let index = Math.floor((size * 90 + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index > size - 1) {
    index = size - 1;
  }
  return sortedRisks[index];
}

function topCategory(entities) {
  if (entities.length === 0) {
    return "NONE";
  }
  const counts = {};
  entities.forEach((entity) => {
    counts[entity.category] = (counts[entity.category] || 0) + 1;
  });
  const names = Object.keys(CATEGORY_WEIGHTS).sort();
  let bestName = "NONE";
  let bestCount = -1;
  for (const name of names) {
    if (counts[name] !== undefined && counts[name] > bestCount) {
      bestName = name;
      bestCount = counts[name];
    }
  }
  return bestName;
}

function evaluateStats(registry) {
  const entities = registry.all();
  const size = entities.length;
  if (size === 0) {
    return ["STATS count=0 open=0 quarantined=0 critical=0 " +
      "mean=0 median=0 p90=0 top=NONE"];
  }
  const risks = entities.map((entity) => entity.risk).sort((a, b) => a - b);
  const [total, openCount, quarantined, critical] = registry.counts();
  const sum = risks.reduce((accumulator, value) => accumulator + value, 0);
  const mean = Math.floor(sum / size);
  return ["STATS count=" + total + " open=" + openCount +
    " quarantined=" + quarantined + " critical=" + critical +
    " mean=" + mean + " median=" + median(risks) +
    " p90=" + percentile90(risks) + " top=" + topCategory(entities)];
}

function detail(registry, scanId) {
  const entity = registry.get(scanId);
  const threats = registry.all().map(
    (item) => threatIndex(item.risk, item.category));
  const mine = threatIndex(entity.risk, entity.category);
  let fewer = 0;
  for (const value of threats) {
    if (value < mine) {
      fewer += 1;
    }
  }
  const pct = Math.floor((1000 * fewer) / threats.length);
  return ["REPORT " + entity.scanId + " target=" + entity.target +
    " risk=" + entity.risk + " threat=" + mine +
    " severity=" + severity(entity.risk) + " status=" + entity.status +
    " size=" + entity.sizeKb + " pct=" + pct +
    " autoq=" + (autoQuarantine(entity) ? 1 : 0)];
}

function handleReport(registry, tokens) {
  if (tokens.length > 2) {
    return { ok: false, err: "SYNTAX" };
  }
  if (tokens.length === 1) {
    return { ok: true, lines: evaluateStats(registry) };
  }
  const scanId = tokens[1];
  if (!validId(scanId)) {
    return { ok: false, err: "BAD_ID" };
  }
  if (!registry.exists(scanId)) {
    return { ok: false, err: "NO_ID" };
  }
  return { ok: true, lines: detail(registry, scanId) };
}

module.exports = { handleReport, evaluateStats };
