"use strict";
const { DomainError, makeDish, makeOrder, modifyOrder, totalOf } = require("./domain");
const { parseChoice, parseCsv, parseInteger, rejectUnknown } = require("./lexer");
function createOperations(registry, journal) {
  const register = (args) => {
    rejectUnknown(args, new Set(["id", "rest", "price", "prep", "tags"]));
    const dish = makeDish(args.id || "", args.rest || "",
      parseInteger(args, "price", 0, 1000000, true),
      parseInteger(args, "prep", 0, 240, true), parseCsv(args, "tags"));
    if (Object.prototype.hasOwnProperty.call(registry.dishes, dish.did)) throw new DomainError("DUP_ID");
    journal.record("REGISTER", registry.snapshot());
    registry.addDish(dish);
    return [`OK REGISTER id=${dish.did}`];
  };
  const place = (args) => {
    rejectUnknown(args, new Set(["id", "dish", "qty", "mode", "slot", "note"]));
    const dish = registry.getDish(args.dish || "");
    const order = makeOrder(args.id || "", dish,
      parseInteger(args, "qty", 1, 9, false, 1),
      parseChoice(args, "mode", ["delivery", "pickup"], "delivery"),
      parseInteger(args, "slot", 0, 1440, true), args.note || "-");
    if (Object.prototype.hasOwnProperty.call(registry.orders, order.oid)) throw new DomainError("DUP_ID");
    journal.record("ORDER", registry.snapshot());
    registry.addOrder(order);
    return [`OK ORDER id=${order.oid} total=${totalOf(order, dish)}`];
  };
  const modify = (args) => {
    rejectUnknown(args, new Set(["id", "qty", "mode", "slot", "note"]));
    if (!["qty", "mode", "slot", "note"].some((key) => key in args)) throw new DomainError("NO_CHANGE");
    const order = registry.getOrder(args.id || "");
    const dish = registry.getDish(order.did);
    const updated = modifyOrder(order, dish,
      parseInteger(args, "qty", 1, 9, false, order.qty),
      parseChoice(args, "mode", ["delivery", "pickup"], order.mode),
      parseInteger(args, "slot", 0, 1440, false, order.slot), args.note || order.note);
    journal.record("MODIFY", registry.snapshot());
    registry.putOrder(updated);
    return [`OK MODIFY id=${updated.oid} total=${totalOf(updated, dish)}`];
  };
  const cancel = (args) => {
    rejectUnknown(args, new Set(["id"]));
    const order = registry.getOrder(args.id || "");
    if (order.status !== "active") throw new DomainError("NOT_ACTIVE");
    journal.record("CANCEL", registry.snapshot());
    registry.putOrder({ ...order, status: "cancelled" });
    return [`OK CANCEL id=${order.oid}`];
  };
  const rollback = (args) => {
    rejectUnknown(args, new Set(["steps"]));
    const steps = parseInteger(args, "steps", 1, 9, true);
    const result = journal.rollback(steps);
    registry.restore(result.state);
    return [`OK ROLLBACK steps=${steps} state=RESTORED`];
  };
  return { register, order: place, modify, cancel, rollback };
}
module.exports = { createOperations };
