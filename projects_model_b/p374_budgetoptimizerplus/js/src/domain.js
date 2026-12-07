"use strict";

const { LexError, checkKeys, parseIntStrict, word } = require("./lexer");
const STATUS_ACTIVE = "ACTIVE";
const MAX_MONEY = 1000000000;
const MAX_FILTER = 1000000000000;
const SORTS = ["spent", "budget", "id", "name"];
const ORDERS = ["asc", "desc"];

function category(raw) {
  return word(raw.toUpperCase(), 1, 12);
}

function validateRegister(pairs) {
  checkKeys(pairs, ["id", "name", "income", "savings"]);
  return {
    id: word(pairs.id, 1, 12),
    name: word(pairs.name, 1, 24),
    income: parseIntStrict(pairs.income, 1, MAX_MONEY),
    savings: parseIntStrict(pairs.savings, 0, 10000),
  };
}

function buildUser(pairs) {
  const fields = validateRegister(pairs);
  return {
    id: fields.id, name: fields.name, income: fields.income,
    savings: fields.savings, status: STATUS_ACTIVE,
    budgets: new Map(), spends: new Map(),
  };
}

function validateBudget(pairs) {
  checkKeys(pairs, ["id", "category", "limit"]);
  return [word(pairs.id, 1, 12), category(pairs.category),
    parseIntStrict(pairs.limit, 0, MAX_MONEY)];
}

function validateSpend(pairs) {
  checkKeys(pairs, ["id", "category", "amount"]);
  return [word(pairs.id, 1, 12), category(pairs.category),
    parseIntStrict(pairs.amount, 1, MAX_MONEY)];
}

function validateRollback(pairs) {
  checkKeys(pairs, ["id", "steps"]);
  return [word(pairs.id, 1, 12), parseIntStrict(pairs.steps, 1, 1000)];
}

function validateFilter(pairs) {
  checkKeys(pairs, ["category"], ["min", "max", "sort", "order"]);
  const result = {
    category: category(pairs.category),
    min: parseIntStrict(pairs.min === undefined ? "0" : pairs.min, 0, MAX_FILTER),
    max: parseIntStrict(pairs.max === undefined ? String(MAX_FILTER) : pairs.max, 0, MAX_FILTER),
    sort: pairs.sort === undefined ? "spent" : pairs.sort,
    order: pairs.order === undefined ? "asc" : pairs.order,
  };
  if (!SORTS.includes(result.sort) || !ORDERS.includes(result.order)) {
    throw new LexError("ARG");
  }
  if (result.min > result.max) throw new LexError("RANGE");
  return result;
}

function validateTop(pairs) {
  checkKeys(pairs, ["n"], ["category"]);
  return {
    n: parseIntStrict(pairs.n, 1, 50),
    category: pairs.category === undefined ? null : category(pairs.category),
  };
}

module.exports = {
  STATUS_ACTIVE, MAX_MONEY, MAX_FILTER, category, validateRegister,
  buildUser, validateBudget, validateSpend, validateRollback,
  validateFilter, validateTop,
};
