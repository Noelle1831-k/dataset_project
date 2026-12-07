"use strict";

// All state transitions: staffing, procurement, pricing, ads and payroll ticks.

const { Err, argInt, idiv, inRange, nameArg, need, skuArg } = require("./parser");
const { MAX_EMPLOYEES, MAX_SKUS } = require("./store");

const SALARY_CAP = 10000000;
const PRICE_CAP = 100000000;
const QTY_CAP = 100000;
const STEP_CAP = 1000;

function hire(state, toks) {
  need(toks, 5);
  const empId = inRange(argInt(toks, 1), 1, 999999);
  const name = nameArg(toks[2]);
  const skill = inRange(argInt(toks, 3), 0, 100);
  const salary = inRange(argInt(toks, 4), 0, SALARY_CAP);
  if (state.employees.has(empId)) {
    throw new Err("DUPLICATE");
  }
  if (state.employees.size >= MAX_EMPLOYEES) {
    throw new Err("LIMIT");
  }
  state.employees.set(empId, { id: empId, name: name, skill: skill, salary: salary });
  return ["OK HIRE " + empId];
}

function fire(state, toks) {
  need(toks, 2);
  const empId = argInt(toks, 1);
  if (!state.employees.has(empId)) {
    throw new Err("NOT_FOUND");
  }
  state.employees.delete(empId);
  return ["OK FIRE " + empId];
}

function payraise(state, toks) {
  need(toks, 3);
  const empId = argInt(toks, 1);
  const pct = inRange(argInt(toks, 2), 0, 100);
  if (!state.employees.has(empId)) {
    throw new Err("NOT_FOUND");
  }
  const rec = state.employees.get(empId);
  const updated = idiv(rec.salary * (100 + pct), 100);
  if (updated > SALARY_CAP) {
    throw new Err("DOMAIN");
  }
  rec.salary = updated;
  return ["OK RAISE " + empId + " " + updated];
}

function buy(state, toks) {
  need(toks, 4);
  const sku = skuArg(toks[1]);
  const qty = inRange(argInt(toks, 2), 1, QTY_CAP);
  const unit = inRange(argInt(toks, 3), 0, PRICE_CAP);
  const total = qty * unit;
  if (total > state.cash) {
    throw new Err("FUNDS");
  }
  if (state.stockTotal() + qty > state.capacity) {
    throw new Err("CAPACITY");
  }
  if (!state.skus.has(sku)) {
    if (state.skus.size >= MAX_SKUS) {
      throw new Err("LIMIT");
    }
    state.skus.set(sku, { qty: 0, price: 0, basis: 0 });
  }
  const rec = state.skus.get(sku);
  rec.qty += qty;
  rec.basis += total;
  state.cash -= total;
  return ["OK BUY " + sku + " " + qty + " " + total];
}

function price(state, toks) {
  need(toks, 3);
  const sku = skuArg(toks[1]);
  const amount = inRange(argInt(toks, 2), 0, PRICE_CAP);
  if (!state.skus.has(sku)) {
    throw new Err("NOT_FOUND");
  }
  state.skus.get(sku).price = amount;
  return ["OK PRICE " + sku + " " + amount];
}

function sell(state, toks) {
  need(toks, 3);
  const sku = skuArg(toks[1]);
  const qty = inRange(argInt(toks, 2), 1, QTY_CAP);
  if (!state.skus.has(sku)) {
    throw new Err("NOT_FOUND");
  }
  const rec = state.skus.get(sku);
  const before = rec.qty;
  if (before < qty) {
    throw new Err("STOCK");
  }
  const revenue = qty * rec.price;
  const removed = idiv(rec.basis * qty, before);
  rec.basis -= removed;
  rec.qty = before - qty;
  if (rec.qty === 0) {
    rec.basis = 0;
  }
  state.cash += revenue;
  state.revenue += revenue;
  state.profit += revenue - removed;
  return ["OK SELL " + sku + " " + qty + " " + revenue];
}

function market(state, toks) {
  need(toks, 2);
  const budget = inRange(argInt(toks, 1), 0, PRICE_CAP);
  if (budget > state.cash) {
    throw new Err("FUNDS");
  }
  state.cash -= budget;
  state.marketing += budget;
  return ["OK MARKET " + budget + " " + state.level()];
}

function step(state, toks) {
  need(toks, 2);
  const ticks = inRange(argInt(toks, 1), 1, STEP_CAP);
  const salaries = state.payroll();
  if (salaries * ticks > state.cash) {
    throw new Err("FUNDS");
  }
  let revenue = 0;
  let i = 0;
  while (i < ticks) {
    state.cash -= salaries;
    state.tick += 1;
    state.marketing = idiv(state.marketing * 9, 10);
    const level = state.level();
    for (const key of state.skuKeys()) {
      const rec = state.skus.get(key);
      if (rec.qty <= 0 || rec.price <= 0) {
        continue;
      }
      let demand = 1 + level;
      if (demand > rec.qty) {
        demand = rec.qty;
      }
      const money = demand * rec.price;
      const removed = idiv(rec.basis * demand, rec.qty);
      rec.basis -= removed;
      rec.qty -= demand;
      if (rec.qty === 0) {
        rec.basis = 0;
      }
      state.cash += money;
      state.revenue += money;
      state.profit += money - removed;
      revenue += money;
    }
    i += 1;
  }
  return ["OK STEP " + ticks + " " + state.tick + " " + state.cash + " " + revenue];
}

module.exports = { hire, fire, payraise, buy, price, sell, market, step };
