"use strict";

const { LexError } = require("./lexer");

const INT_MAX = 1000000000;
const SCORE_LOW = 4000;
const SCORE_STRONG = 7000;

function checkRange(value, low, high) {
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

function createTerritory(fields) {
  return {
    id: fields.id,
    region: fields.region,
    segment: fields.segment,
    product: fields.product,
    quota: checkRange(fields.quota, 0, INT_MAX),
    rep: fields.rep,
    revenue: checkRange(fields.revenue === undefined ? 0 : fields.revenue, 0, INT_MAX),
    customers: checkRange(fields.customers === undefined ? 0 : fields.customers, 0, INT_MAX),
    share: checkRange(fields.share === undefined ? 0 : fields.share, 0, 10000),
  };
}

function updateEntity(entity, changes) {
  const next = { ...entity };
  for (const key of ["quota", "revenue", "customers"]) {
    if (changes[key] !== undefined) next[key] = checkRange(changes[key], 0, INT_MAX);
  }
  if (changes.share !== undefined) next.share = checkRange(changes.share, 0, 10000);
  if (changes.rep !== undefined) next.rep = changes.rep;
  return next;
}

function attainmentBps(entity) {
  if (entity.quota <= 0) return 0;
  return Math.min(Math.floor((entity.revenue * 10000) / entity.quota), 10000);
}

function customerBps(entity) {
  return Math.min(entity.customers * 100, 10000);
}

function territoryScore(entity) {
  return Math.floor((attainmentBps(entity) * 50 + entity.share * 25
    + customerBps(entity) * 25) / 100);
}

function coverageLabel(score) {
  if (score < SCORE_LOW) return "LOW";
  if (score >= SCORE_STRONG) return "STRONG";
  return "BALANCED";
}

module.exports = {
  INT_MAX, SCORE_LOW, SCORE_STRONG, checkRange, createTerritory,
  updateEntity, attainmentBps, customerBps, territoryScore, coverageLabel,
};
