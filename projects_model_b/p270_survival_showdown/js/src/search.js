"use strict";
const { KINDS, enemyState } = require("./domain");
const { checkKeys, decodeChoice, decodeInteger } = require("./lexer");
const { renderEnemy, renderFilterHeader } = require("./metrics");

const SORT_KEYS = ["id", "hp", "threat", "sector"];

function parseFilterArgs(tokens) {
  const err = checkKeys(tokens, ["mode", "key", "value"],
    ["sort", "order", "limit"]);
  if (err) {
    return { options: null, error: err };
  }
  const key = tokens.key;
  if (!["kind", "state", "sector"].includes(key)) {
    return { options: null, error: "BAD_ARG" };
  }
  let parsed;
  if (key === "kind") {
    parsed = decodeChoice(tokens.value, KINDS);
  } else if (key === "state") {
    parsed = decodeChoice(tokens.value, ["active", "down"]);
  } else {
    parsed = decodeInteger(tokens.value, 0, 9);
  }
  if (parsed.error) {
    return { options: null, error: parsed.error };
  }
  const sortKey = tokens.sort === undefined ? "id" : tokens.sort;
  if (!SORT_KEYS.includes(sortKey)) {
    return { options: null, error: "BAD_ARG" };
  }
  const order = tokens.order === undefined ? "asc" : tokens.order;
  if (!["asc", "desc"].includes(order)) {
    return { options: null, error: "BAD_ARG" };
  }
  const limitText = tokens.limit === undefined ? "20" : tokens.limit;
  const limit = decodeInteger(limitText, 1, 50);
  if (limit.error) {
    return { options: null, error: limit.error };
  }
  return { options: [key, parsed.value, sortKey, order, limit.value], error: null };
}

function entityMatches(enemy, key, value) {
  if (key === "kind") {
    return enemy.kind === value;
  }
  if (key === "state") {
    return enemyState(enemy) === value;
  }
  return enemy.sector === value;
}

function primaryOf(enemy, sortKey) {
  if (sortKey === "hp") {
    return enemy.hp;
  }
  if (sortKey === "threat") {
    return enemy.threat;
  }
  if (sortKey === "sector") {
    return enemy.sector;
  }
  return enemy.ident;
}

function sortEntities(enemies, sortKey, order) {
  const ranked = enemies.slice().sort((left, right) => {
    if (left.ident < right.ident) {
      return -1;
    }
    if (left.ident > right.ident) {
      return 1;
    }
    return 0;
  });
  ranked.sort((left, right) => {
    const a = primaryOf(left, sortKey);
    const b = primaryOf(right, sortKey);
    let delta;
    if (typeof a === "number") {
      delta = a - b;
    } else {
      delta = a < b ? -1 : (a > b ? 1 : 0);
    }
    return order === "desc" ? -delta : delta;
  });
  return ranked;
}

function buildFilter(registry, tokens) {
  const { options, error } = parseFilterArgs(tokens);
  if (error) {
    return { lines: [], error };
  }
  const [key, value, sortKey, order, limit] = options;
  const matches = registry.all().filter((enemy) => entityMatches(enemy, key, value));
  const ranked = sortEntities(matches, sortKey, order);
  const shown = ranked.slice(0, limit);
  const lines = [renderFilterHeader(matches.length, shown.length, registry.total())];
  for (const enemy of shown) {
    lines.push(renderEnemy(enemy));
  }
  return { lines, error: null };
}

module.exports = { buildFilter, parseFilterArgs, sortEntities };
