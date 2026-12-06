"use strict";

const parser = require("./parser");

function popcount(value) {
  let bits = 0;
  let mask = value;
  while (mask > 0) {
    bits += mask & 1;
    mask >>= 1;
  }
  return bits;
}

function threatOf(rec) {
  const weight = parser.CLASS_WEIGHT[rec.cls];
  const base = Math.floor(rec.score * weight / 100);
  let sizeBonus = Math.floor(rec.size / 256);
  if (sizeBonus > 10) {
    sizeBonus = 10;
  }
  const total = base + popcount(rec.flags) * 3 + sizeBonus;
  return total > 100 ? 100 : total;
}

function verdictOf(threat) {
  if (threat >= 85) {
    return "critical";
  }
  if (threat >= 65) {
    return "high";
  }
  if (threat >= 40) {
    return "medium";
  }
  if (threat >= 15) {
    return "low";
  }
  return "benign";
}

function actionOf(threat) {
  if (threat >= 85) {
    return "quarantine";
  }
  if (threat >= 65) {
    return "isolate";
  }
  if (threat >= 40) {
    return "review";
  }
  if (threat >= 15) {
    return "monitor";
  }
  return "allow";
}

function compareRanked(left, right) {
  if (left.threat !== right.threat) {
    return right.threat - left.threat;
  }
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.rec.fid < right.rec.fid) {
    return -1;
  }
  if (left.rec.fid > right.rec.fid) {
    return 1;
  }
  return 0;
}

function cmdTop(tokens, st) {
  if (!parser.validateArity(tokens, 2)) {
    return parser.errorLine("ARG_COUNT");
  }
  const limit = parser.parseIntStrict(tokens[1], 1, 1000);
  if (limit === null) {
    return parser.errorLine("BAD_INT");
  }
  const ranked = [];
  const records = st.all();
  for (let i = 0; i < records.length; i += 1) {
    const rec = records[i];
    ranked.push({ threat: threatOf(rec), score: rec.score, rec: rec });
  }
  ranked.sort(compareRanked);
  if (ranked.length === 0) {
    return ["EMPTY"];
  }
  const lines = [];
  let count = 0;
  for (let i = 0; i < ranked.length; i += 1) {
    if (count >= limit) {
      break;
    }
    count += 1;
    const row = ranked[i];
    lines.push("RANK " + String(count) + " " + row.rec.fid + " " +
      String(row.threat) + " " + verdictOf(row.threat));
  }
  return lines;
}

module.exports = { popcount, threatOf, verdictOf, actionOf, cmdTop };
