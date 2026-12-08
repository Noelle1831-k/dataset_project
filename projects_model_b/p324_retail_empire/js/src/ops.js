"use strict";

const {
  MAX_SKUS, MAX_STOCK, addStock, getSku, makeStore, sellDay,
} = require("./domain");
const { parseInteger, validateId, validateSku } = require("./lexer");

function fail(code) {
  return { ok: false, code, line: "" };
}

function okay(line) {
  return { ok: true, code: null, line };
}

function applyMutation(reg, parsed, log, record) {
  const cmd = parsed.cmd;
  const args = parsed.args;
  if (cmd === "OPEN") {
    if (args.length !== 3) return fail("ARG");
    const [sid, region, cashToken] = args;
    if (!validateId(sid)) return fail("ID");
    if (!validateId(region)) return fail("REGION");
    const cash = parseInteger(cashToken, 10000, 1000000000);
    if (cash === null) return fail("ARG");
    const code = reg.add(makeStore(sid, region, cash));
    if (code !== null) return fail(code);
    if (record && log) log.append(parsed);
    return okay(`OK OPENED ${sid} CASH=${cash}`);
  }
  if (cmd === "BUY") {
    if (args.length !== 4) return fail("ARG");
    const [sid, sku, qtyToken, costToken] = args;
    const store = reg.find(sid);
    if (store === null) return fail("NOT_FOUND");
    if (!validateSku(sku)) return fail("SKU");
    const qty = parseInteger(qtyToken, 1, 500);
    const cost = parseInteger(costToken, 1, 1000000);
    if (qty === null || cost === null) return fail("ARG");
    const item = getSku(store, sku);
    const held = item === null ? 0 : item.qty;
    if (held + qty > MAX_STOCK) return fail("RANGE");
    if (item === null && Object.keys(store.items).length >= MAX_SKUS) return fail("CAPACITY");
    if (store.cash < qty * cost) return fail("FUNDS");
    addStock(store, sku, qty, cost);
    if (record && log) log.append(parsed);
    return okay(`OK BOUGHT ${sid} ${sku} QTY=${held + qty} CASH=${store.cash}`);
  }
  if (cmd === "PRICE") {
    if (args.length !== 3) return fail("ARG");
    const [sid, sku, priceToken] = args;
    const store = reg.find(sid);
    if (store === null) return fail("NOT_FOUND");
    const item = getSku(store, sku);
    if (item === null) return fail("SKU");
    const price = parseInteger(priceToken, 1, 10000000);
    if (price === null) return fail("PRICE");
    item.price = price;
    if (record && log) log.append(parsed);
    return okay(`OK PRICED ${sid} ${sku} PRICE=${price}`);
  }
  if (cmd === "CAMPAIGN") {
    if (args.length !== 4) return fail("ARG");
    const [sid, budgetToken, liftToken, daysToken] = args;
    const store = reg.find(sid);
    if (store === null) return fail("NOT_FOUND");
    const budget = parseInteger(budgetToken, 100, 100000000);
    const lift = parseInteger(liftToken, 0, 4000);
    const days = parseInteger(daysToken, 1, 30);
    if (budget === null || lift === null || days === null) return fail("ARG");
    if (store.cash < budget) return fail("FUNDS");
    store.cash -= budget;
    store.liftBps = Math.max(store.liftBps, lift);
    store.liftDays = Math.max(store.liftDays, days);
    if (record && log) log.append(parsed);
    return okay(`OK CAMPAIGN ${sid} LIFT=${lift} DAYS=${days} CASH=${store.cash}`);
  }
  if (cmd === "STEP") {
    if (args.length !== 1) return fail("ARG");
    const days = parseInteger(args[0], 1, 30);
    if (days === null) return fail("ARG");
    let revenue = 0;
    let units = 0;
    for (let day = 0; day < days; day += 1) {
      for (const store of reg.ordered()) {
        const sold = sellDay(store);
        revenue += sold.revenue;
        units += sold.units;
        store.days += 1;
        if (store.liftDays > 0) {
          store.liftDays -= 1;
          if (store.liftDays === 0) store.liftBps = 0;
        }
      }
    }
    let cash = 0;
    for (const store of reg.ordered()) cash += store.cash;
    if (record && log) log.append(parsed);
    return okay(`OK STEPPED DAYS=${days} REVENUE=${revenue} UNITS=${units} CASH=${cash}`);
  }
  return fail("STATE");
}

function rebuild(reg, entries) {
  reg.reset();
  for (const entry of entries) {
    const parsed = { cmd: entry.cmd, args: entry.args.slice() };
    if (!applyMutation(reg, parsed, null, false).ok) return false;
  }
  return true;
}

module.exports = { applyMutation, rebuild };
