"use strict";
const { OPEN, CLOSED, buildSale, transition, withAmount, validGoal } = require("./domain");

function applyRegister(registry, journal, ident, rep, region, amount, maximum) {
  if (registry.exists(ident)) return "ERR EXISTS";
  const sale = buildSale(ident, rep, region, amount, maximum);
  if (sale === null) return "ERR ARG";
  journal.checkpoint(registry);
  registry.add(sale);
  return "OK REGISTER id=" + ident + " status=OPEN amount=" + amount;
}

function applyUpdate(registry, journal, ident, amount, maximum) {
  const sale = registry.get(ident);
  if (sale === undefined) return "ERR NOT_FOUND";
  if (amount < 0 || amount > maximum) return "ERR RANGE";
  journal.checkpoint(registry);
  registry.replace(withAmount(sale, amount));
  return "OK UPDATE id=" + ident + " amount=" + amount;
}

function applyClose(registry, journal, ident) {
  const sale = registry.get(ident);
  if (sale === undefined) return "ERR NOT_FOUND";
  if (sale.status !== OPEN) return "ERR STATE";
  journal.checkpoint(registry);
  registry.replace(transition(sale, CLOSED));
  return "OK CLOSE id=" + ident + " amount=" + sale.amount;
}

function applyRemove(registry, journal, ident) {
  if (!registry.exists(ident)) return "ERR NOT_FOUND";
  journal.checkpoint(registry);
  registry.remove(ident);
  return "OK REMOVE id=" + ident;
}

function applyGoal(registry, journal, rep, target, minimum, maximum) {
  if (!validGoal(target, minimum, maximum)) return "ERR ARG";
  journal.checkpoint(registry);
  registry.setGoal(rep, target);
  return "OK GOAL rep=" + rep + " target=" + target;
}

module.exports = { applyRegister, applyUpdate, applyClose, applyRemove, applyGoal };
