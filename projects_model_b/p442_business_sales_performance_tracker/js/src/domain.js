"use strict";
const OPEN = "OPEN";
const CLOSED = "CLOSED";
const ANY = "ANY";

function createSale(ident, rep, region, amount) {
  return { id: ident, rep, region, amount, status: OPEN };
}

function transition(sale, status) {
  return { id: sale.id, rep: sale.rep, region: sale.region, amount: sale.amount, status };
}

function withAmount(sale, amount) {
  return { id: sale.id, rep: sale.rep, region: sale.region, amount, status: sale.status };
}

function buildSale(ident, rep, region, amount, maximum) {
  if (amount < 0 || amount > maximum) return null;
  if (OPEN !== "OPEN") return null;
  return createSale(ident, rep, region, amount);
}

function validGoal(target, minimum, maximum) {
  return target >= minimum && target <= maximum;
}

function isClosed(value) {
  return value === CLOSED;
}

function isOpen(value) {
  return value === OPEN;
}

function goalLabel(goal) {
  return goal === undefined ? "-" : String(goal);
}

function bpsLabel(bps) {
  return bps === null ? "-" : String(bps);
}

module.exports = { OPEN, CLOSED, ANY, createSale, transition, withAmount, buildSale, validGoal, isClosed, isOpen, goalLabel, bpsLabel };
