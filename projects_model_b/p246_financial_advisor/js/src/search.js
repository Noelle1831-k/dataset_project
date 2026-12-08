"use strict";

const { PRODUCTS, scoreOf } = require("./domain");

function matches(client, criteria) {
  if (criteria.risk !== undefined && client.risk !== criteria.risk) {
    return false;
  }
  if (criteria.minBudget !== undefined && client.budget < criteria.minBudget) {
    return false;
  }
  if (criteria.maxBudget !== undefined && client.budget > criteria.maxBudget) {
    return false;
  }
  if (criteria.product !== undefined && client.allocations[criteria.product] <= 0) {
    return false;
  }
  return true;
}

function compareId(left, right) {
  if (left.cid < right.cid) {
    return -1;
  }
  if (left.cid > right.cid) {
    return 1;
  }
  return 0;
}

function compareClients(left, right, mode) {
  if (mode === "budget") {
    return (right.budget - left.budget) || compareId(left, right);
  }
  if (mode === "score") {
    return (scoreOf(right) - scoreOf(left)) || compareId(left, right);
  }
  return compareId(left, right);
}

function filterClients(registry, criteria) {
  const rows = registry.ordered().filter((client) => matches(client, criteria));
  rows.sort((left, right) => compareClients(left, right, criteria.sort));
  if (criteria.limit !== undefined && rows.length > criteria.limit) {
    return rows.slice(0, criteria.limit);
  }
  return rows;
}

function topClients(registry, k) {
  const rows = registry.ordered();
  rows.sort((left, right) => compareClients(left, right, "score"));
  return rows.slice(0, k);
}

function validateProduct(code) {
  return Object.prototype.hasOwnProperty.call(PRODUCTS, code);
}

module.exports = { matches, compareClients, filterClients, topClients, validateProduct };
