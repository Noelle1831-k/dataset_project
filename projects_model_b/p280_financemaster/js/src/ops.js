"use strict";

const { MONEY_MAX, REV_MAX, STEP_MAX, applyEffect, createCompany, kindOf,
  marginBp, profitRate, revenueRate, score, statusLabel, validateEffect,
  verdict } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const UNDO_MAX = 1024;

function createEngine() {
  let company = null;
  const registry = createRegistry();
  const journal = createJournal();

  function ready() {
    return company !== null;
  }

  function init(cash, revenue, opex) {
    if (company !== null) {
      return { ok: false, code: "ALREADY_INIT" };
    }
    const limits = [[cash, MONEY_MAX], [revenue, REV_MAX], [opex, MONEY_MAX]];
    for (const pair of limits) {
      if (pair[0] < 0 || pair[0] > pair[1]) {
        return { ok: false, code: "RANGE" };
      }
    }
    company = createCompany(cash, revenue, opex);
    return { ok: true, payload: { cash, revenue, opex, turn: company.turn } };
  }

  function act(kindText, amount) {
    if (!ready()) {
      return { ok: false, code: "NOT_INIT" };
    }
    if (company.bankrupt) {
      return { ok: false, code: "BANKRUPT" };
    }
    const kind = kindOf(kindText);
    if (kind === null) {
      return { ok: false, code: "UNKNOWN_KIND" };
    }
    const policy = validateEffect(company, kind, amount);
    if (policy !== null) {
      return { ok: false, code: policy };
    }
    journal.record(company);
    const committedTurn = company.turn;
    applyEffect(company, kind, amount);
    company.turn += 1;
    const action = registry.add(kind, amount, committedTurn);
    return { ok: true, payload: { id: action.id, turn: company.turn,
      cash: company.cash, score: score(company) } };
  }

  function step(count) {
    if (!ready()) {
      return { ok: false, code: "NOT_INIT" };
    }
    if (company.bankrupt) {
      return { ok: false, code: "BANKRUPT" };
    }
    if (count < 1 || count > STEP_MAX) {
      return { ok: false, code: "RANGE" };
    }
    for (let i = 0; i < count; i += 1) {
      company.cash += profitRate(company);
      company.turn += 1;
      if (company.cash < 0) {
        company.bankrupt = true;
        break;
      }
    }
    return { ok: true, payload: { turn: company.turn, cash: company.cash,
      revenue: revenueRate(company), opex: company.opex,
      profit: profitRate(company) } };
  }

  function undo(count) {
    if (!ready()) {
      return { ok: false, code: "NOT_INIT" };
    }
    if (count < 1 || count > UNDO_MAX) {
      return { ok: false, code: "RANGE" };
    }
    if (journal.depth() === 0) {
      return { ok: false, code: "EMPTY" };
    }
    if (!journal.canUndo(count) || registry.activeCount() < count) {
      return { ok: false, code: "NOT_FOUND" };
    }
    const voided = registry.voidLast(count);
    const restored = journal.rollback(count);
    if (voided < 0 || restored === null) {
      return { ok: false, code: "NOT_FOUND" };
    }
    company = restored;
    return { ok: true, payload: { reverted: voided, turn: company.turn,
      cash: company.cash, actions: registry.activeCount() } };
  }

  function report() {
    if (!ready()) {
      return { ok: false, code: "NOT_INIT" };
    }
    const alerts = [];
    if (company.priceBp > 12000) {
      alerts.push("PRICE_HIGH");
    }
    if (company.marketBp < 8000) {
      alerts.push("MARKET_WEAK");
    }
    if (company.opex > company.revenue) {
      alerts.push("COST_HEAVY");
    }
    const state = { cash: company.cash, revenue: company.revenue,
      opex: company.opex, priceBp: company.priceBp, staff: company.staff,
      marketBp: company.marketBp, turn: company.turn,
      actions: registry.activeCount(), status: statusLabel(company) };
    return { ok: true, payload: { score: score(company),
      profit: profitRate(company), marginBp: marginBp(company),
      verdict: verdict(company), state, alerts } };
  }

  return { registry, journal, ready, init, act, step, undo, report };
}

module.exports = { createEngine, UNDO_MAX };
