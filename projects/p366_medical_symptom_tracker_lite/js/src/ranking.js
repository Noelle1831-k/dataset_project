"use strict";

// Integer risk scoring and deterministic top-K selection.

const parser = require("./parser");

const RISK_SCALE = 1000;
const RISK_DEN = 1440;
const K_MIN = 1;
const K_MAX = 100;

function riskScore(item) {
  const base = item.severity * RISK_SCALE;
  const extra = Math.floor((item.duration * RISK_SCALE) / RISK_DEN);
  return base + extra;
}

function compareRank(left, right) {
  const leftRisk = riskScore(left);
  const rightRisk = riskScore(right);
  if (leftRisk !== rightRisk) {
    return rightRisk - leftRisk;
  }
  if (left.severity !== right.severity) {
    return right.severity - left.severity;
  }
  if (left.duration !== right.duration) {
    return right.duration - left.duration;
  }
  return left.id - right.id;
}

function selectTop(ctx, k) {
  const ordered = ctx.store.records.slice().sort(compareRank);
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  return ordered.slice(0, limit);
}

function handleRank(ctx, toks) {
  const k = parser.parseRange(toks[1], K_MIN, K_MAX);
  if (k === null) {
    return ["ERR BAD_K"];
  }
  const rows = selectTop(ctx, k);
  const out = [];
  let index = 0;
  while (index < rows.length) {
    const item = rows[index];
    out.push("K " + String(item.id) + " " + String(riskScore(item)));
    index += 1;
  }
  out.push("END " + String(rows.length));
  return out;
}

module.exports = { RISK_SCALE, riskScore, compareRank, selectTop, handleRank };
