"use strict";

const { LexError, checkIdent, parseInteger } = require("./lexer");

const RISK_TIERS = { low: 0, mid: 1, high: 2 };
const PRODUCTS = {
  bond: { risk: 0, bps: 300 },
  cash: { risk: 0, bps: 100 },
  equity: { risk: 2, bps: 700 },
  fund: { risk: 1, bps: 450 },
};
const PRODUCT_ORDER = ["bond", "cash", "equity", "fund"];
const MAX_BUDGET = 1000000000000;
const MAX_AMOUNT = 1000000000000;
const MAX_ID = 16;
const MAX_NAME = 20;

function buildClient(fields) {
  const cid = checkIdent(fields.client, MAX_ID, false);
  const name = checkIdent(fields.name, MAX_NAME, true);
  const budget = parseInteger(fields.budget, 0, MAX_BUDGET);
  const risk = fields.risk;
  if (!Object.prototype.hasOwnProperty.call(RISK_TIERS, risk)) {
    throw new LexError("ARG");
  }
  const allocations = {};
  PRODUCT_ORDER.forEach((code) => {
    allocations[code] = 0;
  });
  return { cid, name, budget, risk, allocations };
}

function invested(client) {
  return PRODUCT_ORDER.reduce((total, code) => total + client.allocations[code], 0);
}

function freeBudget(client) {
  return client.budget - invested(client);
}

function gainOf(client) {
  let total = 0;
  PRODUCT_ORDER.forEach((code) => {
    total += Math.floor(client.allocations[code] * PRODUCTS[code].bps / 10000);
  });
  return total;
}

function scoreOf(client) {
  return client.budget + gainOf(client);
}

function compatible(clientRisk, product) {
  return PRODUCTS[product].risk <= RISK_TIERS[clientRisk];
}

module.exports = {
  RISK_TIERS,
  PRODUCTS,
  PRODUCT_ORDER,
  MAX_BUDGET,
  MAX_AMOUNT,
  MAX_ID,
  MAX_NAME,
  buildClient,
  invested,
  freeBudget,
  gainOf,
  scoreOf,
  compatible,
};
