"use strict";

const { DomainError, StoreState, validSku } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  const engine = {
    state: new StoreState(),
    registry: createRegistry(),
    journal: createJournal(),
  };

  engine.requireReady = function requireReady() {
    if (!engine.state.ready) throw new DomainError("STATE");
  };

  engine.initialize = function initialize(cash, capacity, staff) {
    engine.state = new StoreState(cash, capacity, staff);
    engine.state.ready = true;
    engine.registry = createRegistry();
    engine.journal.reset(engine.state, engine.registry);
    return `OK INIT cash=${cash} capacity=${capacity} staff=${staff} day=0`;
  };

  engine.stock = function stock(sku, qty, cost, price) {
    const key = sku.toLowerCase();
    if (!validSku(key)) throw new DomainError("ARG");
    let total = engine.registry.totalStock();
    if (total + qty > engine.state.capacity) throw new DomainError("CAPACITY");
    const outlay = qty * cost;
    if (outlay > engine.state.cash) throw new DomainError("FUNDS");
    engine.state.cash -= outlay;
    const product = engine.registry.restock(key, qty, cost, price);
    engine.journal.commit(engine.state, engine.registry);
    total += qty;
    return `OK STOCK sku=${product.sku} stock=${total} cash=${engine.state.cash}`;
  };

  engine.tick = function tick(demand, staff, marketing) {
    engine.requireReady();
    const products = engine.registry.products();
    const scores = products.map((product) => Math.floor(10000 / product.price));
    const totalScore = scores.reduce((sum, score) => sum + score, 0);
    const effective = demand + staff * 10 + Math.floor(marketing / 100);
    let revenue = 0;
    let cogs = 0;
    let soldUnits = 0;
    for (let index = 0; index < products.length; index += 1) {
      const product = products[index];
      const potential = totalScore > 0 ? Math.floor(effective * scores[index] / totalScore) : 0;
      const sold = Math.min(product.qty, potential);
      product.qty -= sold;
      soldUnits += sold;
      revenue += sold * product.price;
      cogs += sold * product.cost;
      const prior = engine.state.soldBySku[product.sku] ?? 0;
      engine.state.soldBySku[product.sku] = prior + sold;
    }
    const expenses = cogs + staff * 500 + marketing + 1000;
    engine.state.day += 1;
    engine.state.staff = staff;
    engine.state.cash += revenue - expenses;
    engine.state.revenue += revenue;
    engine.state.expense += expenses;
    engine.state.unitsSold += soldUnits;
    engine.journal.commit(engine.state, engine.registry);
    const lines = [`OK TICK day=${engine.state.day} sold=${soldUnits} revenue=${revenue} profit=${revenue - expenses} cash=${engine.state.cash}`];
    if (engine.state.cash < 0) lines.push("ALERT low_cash");
    if (engine.registry.totalStock() < Math.floor(engine.state.capacity / 10)) lines.push("ALERT low_stock");
    return lines;
  };

  engine.rollback = function rollback(steps) {
    engine.requireReady();
    const restored = engine.journal.rollback(steps);
    engine.state = restored.state;
    engine.registry = restored.registry;
    return `OK ROLLBACK day=${engine.state.day} cash=${engine.state.cash} stock=${engine.registry.totalStock()} cursor=${engine.journal.cursor}`;
  };

  return engine;
}

module.exports = { createEngine };
