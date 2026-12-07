"use strict";

const MARGIN_SCALE = 10000;
const MAX_ID_LEN = 32;
const MAX_AMOUNT = 100000000;
const MAX_ENTITIES = 2048;
const STRONG_BPS = 3000;
const SOLID_BPS = 2000;
const FAIR_BPS = 1000;

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  const negative = (numerator < 0) !== (denominator < 0);
  const quotient = Math.floor(Math.abs(numerator) / Math.abs(denominator));
  return negative ? -quotient : quotient;
}

function marginBps(revenue, cost) {
  if (revenue <= 0) {
    return 0;
  }
  return truncDiv((revenue - cost) * MARGIN_SCALE, revenue);
}

function formatPct(bps) {
  const sign = bps < 0 ? "-" : "";
  const value = Math.abs(bps);
  const fraction = String(value % 100).padStart(2, "0");
  return `${sign}${Math.floor(value / 100)}.${fraction}`;
}

function validId(value) {
  return typeof value === "string" && /^[A-Za-z0-9_-]{1,32}$/.test(value);
}

function gradeFor(profit, bps) {
  if (profit < 0) {
    return "L";
  }
  if (bps >= STRONG_BPS) {
    return "A";
  }
  if (bps >= SOLID_BPS) {
    return "B";
  }
  if (bps >= FAIR_BPS) {
    return "C";
  }
  return "D";
}

function alertFor(profit, bps) {
  if (profit < 0) {
    return "LOSS";
  }
  if (bps < FAIR_BPS) {
    return "THIN";
  }
  if (bps < SOLID_BPS) {
    return "FAIR";
  }
  if (bps < STRONG_BPS) {
    return "SOLID";
  }
  return "STRONG";
}

function createEntity(entityId, revenue, cost) {
  if (!validId(entityId)) {
    throw new Error("invalid id");
  }
  if (revenue < 0 || revenue > MAX_AMOUNT || cost < 0 || cost > MAX_AMOUNT) {
    throw new Error("invalid amount");
  }
  const profit = revenue - cost;
  const bps = marginBps(revenue, cost);
  return {
    id: entityId,
    revenue,
    cost,
    profit,
    bps,
    grade: gradeFor(profit, bps),
    alert: alertFor(profit, bps),
  };
}

module.exports = {
  MARGIN_SCALE,
  MAX_ID_LEN,
  MAX_AMOUNT,
  MAX_ENTITIES,
  truncDiv,
  marginBps,
  formatPct,
  validId,
  gradeFor,
  alertFor,
  createEntity,
};
