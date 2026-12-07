"use strict";

const { classScore, sortedClasses } = require("./ranking");

function matchesRole(item, role) {
  if (item.role === role) {
    return true;
  }
  return false;
}

function selectByRole(items, role) {
  const selected = [];
  for (const item of items) {
    if (matchesRole(item, role)) {
      selected.push(item);
    }
  }
  return selected;
}

function formatClass(item) {
  const score = classScore(item);
  return `CLASS ${item.cid} ${item.name} ${item.role} ${item.atk} ${item.dfn} ${item.util} ${item.cost} ${score}`;
}

function queryRole(store, role) {
  const items = sortedClasses(store);
  const selected = selectByRole(items, role);
  const lines = [`QUERY role=${role} count=${selected.length}`];
  for (const item of selected) {
    lines.push(formatClass(item));
  }
  return lines;
}

module.exports = { matchesRole, selectByRole, formatClass, queryRole };
