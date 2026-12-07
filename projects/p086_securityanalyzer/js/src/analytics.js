"use strict";

const { openFindings } = require("./query");
const { scoreRows } = require("./ranking");
const { compareId } = require("./store");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) / 2);
  return ordered[index];
}

function criticalCount(store) {
  let count = 0;
  for (const vuln of openFindings(store)) {
    if (vuln.severity === 4) {
      count += 1;
    }
  }
  return count;
}

function auditSummary(store) {
  const rows = scoreRows(store);
  let total = 0;
  for (const row of rows) {
    total += row.score;
  }
  const assets = store.assetCount();
  const mean = assets > 0 ? Math.floor(total / assets) : 0;
  const scores = rows.map((row) => row.score);
  const median = lowerMedian(scores);
  const vulns = store.vulnCount();
  const opened = openFindings(store).length;
  const patched = vulns - opened;
  let text = `AUDIT assets=${assets} vulns=${vulns} unpatched=${opened}`;
  text += ` patched=${patched} total_risk=${total} mean_risk=${mean}`;
  text += ` median_risk=${median} critical=${criticalCount(store)}`;
  return text;
}

module.exports = { lowerMedian, criticalCount, auditSummary, compareId };
