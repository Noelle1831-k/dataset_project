const {
  DomainError,
  basketTotals,
  deliveryFee,
  createItem,
  createSubscriber,
  planCapacity,
  planBudget,
} = require("./domain");
const metrics = require("./metrics");

function createOperationEngine(registry, journal) {
  function register(uid, plan, zipcode) {
    const user = registry.addUser(createSubscriber(uid, plan, zipcode));
    return [metrics.renderRegister(user)];
  }

  function catalog(itemId, restaurant, price, prep, slots) {
    const item = registry.addItem(createItem(itemId, restaurant, price, prep, slots));
    return [metrics.renderItem(item)];
  }

  function select(uid, itemId, qty) {
    const user = registry.getUser(uid);
    registry.getItem(itemId);
    const proposed = new Map(user.selections);
    proposed.set(itemId, qty);
    const totals = basketTotals(proposed, registry.menu);
    const capacity = planCapacity(user.plan);
    const budget = planBudget(user.plan);
    if (totals.meals > capacity) {
      throw new DomainError("LIMIT");
    }
    if (totals.subtotal > budget) {
      throw new DomainError("BUDGET");
    }
    journal.capture(user);
    user.selections = proposed;
    user.version += 1;
    return [metrics.renderBasket("SELECT", user, itemId, qty, totals.meals, totals.subtotal)];
  }

  function cancel(uid, itemId) {
    const user = registry.getUser(uid);
    if (!user.selections.has(itemId)) {
      throw new DomainError("EMPTY");
    }
    const proposed = new Map(user.selections);
    proposed.delete(itemId);
    const totals = basketTotals(proposed, registry.menu);
    journal.capture(user);
    user.selections = proposed;
    user.version += 1;
    return [metrics.renderBasket("CANCEL", user, itemId, 0, totals.meals, totals.subtotal)];
  }

  function schedule(uid, day, window) {
    const user = registry.getUser(uid);
    const totals = registry.basket(user);
    const fee = deliveryFee(user.plan);
    journal.capture(user);
    user.day = day;
    user.window = window;
    user.version += 1;
    return [metrics.renderSchedule(user, fee, totals.subtotal)];
  }

  function rollback(uid) {
    const user = registry.getUser(uid);
    journal.restore(user);
    const totals = registry.basket(user);
    return [metrics.renderRollback(user, totals.meals, totals.subtotal)];
  }

  return { registry, register, catalog, select, cancel, schedule, rollback };
}

module.exports = { createOperationEngine };
