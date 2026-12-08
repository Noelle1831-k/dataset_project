"use strict";

const { clamp, idiv } = require("./lexer");

const KIND_INVEST = "INVEST";
const KIND_PRICE = "PRICE";
const KIND_HIRE = "HIRE";
const KIND_CUT = "CUT";
const KIND_MARKET = "MARKET";
const KINDS = [KIND_INVEST, KIND_PRICE, KIND_HIRE, KIND_CUT, KIND_MARKET];

const STATUS_OK = 0;
const STATUS_VOID = 1;
const STATUS_LABELS = { 0: "OK", 1: "VOID" };

const PRICE_MIN = 5000;
const PRICE_MAX = 15000;
const MARKET_MIN = 0;
const MARKET_MAX = 20000;
const HIRE_MAX = 50;
const STEP_MAX = 50;
const MONEY_MAX = 1000000000000;
const REV_MAX = 10000000;
const AMOUNT_MAX = 1000000000;
const TURN_START = 1;

function kindOf(text) {
  const candidate = (text || "").trim().toUpperCase();
  return KINDS.indexOf(candidate) >= 0 ? candidate : null;
}

function createCompany(cash, revenue, opex) {
  return {
    cash, revenue, opex,
    priceBp: 10000,
    staff: 0,
    marketBp: 10000,
    turn: TURN_START,
    bankrupt: false,
  };
}

function cloneCompany(company) {
  return Object.assign({}, company);
}

function revenueRate(company) {
  const elastic = 10000 - idiv(company.priceBp - 10000, 4);
  const gross = idiv(company.revenue * elastic, 10000);
  return idiv(gross * company.marketBp, 10000);
}

function profitRate(company) {
  return revenueRate(company) - company.opex;
}

function score(company) {
  return idiv(company.cash, 1000) + idiv(profitRate(company), 100)
    + idiv(company.marketBp - 10000, 20);
}

function verdict(company) {
  if (company.bankrupt) {
    return "BANKRUPT";
  }
  const profit = profitRate(company);
  if (profit > 0) {
    return "PROFITABLE";
  }
  if (profit === 0) {
    return "BREAKEVEN";
  }
  return "LOSS";
}

function marginBp(company) {
  const gross = revenueRate(company);
  return gross > 0 ? idiv(profitRate(company) * 10000, gross) : 0;
}

function statusLabel(company) {
  return company.bankrupt ? "BANKRUPT" : "ACTIVE";
}

function validateEffect(company, kind, amount) {
  if (kind === KIND_PRICE) {
    return amount >= PRICE_MIN && amount <= PRICE_MAX ? null : "RANGE";
  }
  if (amount < 1 || amount > AMOUNT_MAX) {
    return "RANGE";
  }
  if (kind === KIND_HIRE && amount > HIRE_MAX) {
    return "RANGE";
  }
  if (kind === KIND_CUT && amount > company.opex) {
    return "RANGE";
  }
  if (kind === KIND_MARKET && amount > company.cash) {
    return "RANGE";
  }
  return null;
}

function applyEffect(company, kind, amount) {
  if (kind === KIND_INVEST) {
    company.cash -= amount;
    company.revenue += Math.floor(amount * 4 / 100);
    company.marketBp = clamp(company.marketBp + Math.floor(amount / 1000),
      MARKET_MIN, MARKET_MAX);
  } else if (kind === KIND_PRICE) {
    company.priceBp = amount;
    if (amount > 10000) {
      company.marketBp = clamp(
        company.marketBp - Math.floor((amount - 10000) / 200),
        MARKET_MIN, MARKET_MAX);
    }
  } else if (kind === KIND_HIRE) {
    company.staff += amount;
    company.opex += amount * 3000;
    company.revenue += amount * 1500;
  } else if (kind === KIND_CUT) {
    company.opex -= amount;
    company.cash -= Math.floor(amount * 15 / 100);
    company.marketBp = clamp(company.marketBp - Math.floor(amount / 2000),
      MARKET_MIN, MARKET_MAX);
  } else if (kind === KIND_MARKET) {
    company.cash -= amount;
    company.marketBp = clamp(company.marketBp + Math.floor(amount / 500),
      MARKET_MIN, MARKET_MAX);
  }
  if (company.cash < 0) {
    company.bankrupt = true;
  }
}

module.exports = {
  KIND_INVEST, KIND_PRICE, KIND_HIRE, KIND_CUT, KIND_MARKET, KINDS,
  STATUS_OK, STATUS_VOID, STATUS_LABELS, PRICE_MIN, PRICE_MAX, MARKET_MIN,
  MARKET_MAX, HIRE_MAX, STEP_MAX, MONEY_MAX, REV_MAX, AMOUNT_MAX, TURN_START,
  kindOf, createCompany, cloneCompany, revenueRate, profitRate, score, verdict,
  marginBp, statusLabel, validateEffect, applyEffect,
};
