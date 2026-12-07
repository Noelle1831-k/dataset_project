"use strict";
// Predicate filtering, multi-key ordering, and top-K leaderboard selection.
const domain = require("./domain");
const lexer = require("./lexer");

function filterRegions(registry, fields) {
  const terrain = lexer.enumField(fields, "terrain", "any", ["any"].concat(domain.TERRAIN_NAMES));
  if (terrain.err !== null) return { rows: null, err: terrain.err };
  const owner = lexer.enumField(fields, "owner", "any", ["any"].concat(domain.OWNER_NAMES));
  if (owner.err !== null) return { rows: null, err: owner.err };
  const minValue = lexer.intField(fields, "min_value", 0, 0, 10000);
  if (minValue.err !== null) return { rows: null, err: minValue.err };
  const maxDefense = lexer.intField(fields, "max_defense", 10000, 0, 10000);
  if (maxDefense.err !== null) return { rows: null, err: maxDefense.err };
  const sort = lexer.enumField(fields, "sort", "id", ["id", "value", "defense"]);
  if (sort.err !== null) return { rows: null, err: sort.err };
  const order = lexer.enumField(fields, "order", "asc", ["asc", "desc"]);
  if (order.err !== null) return { rows: null, err: order.err };
  const top = lexer.intField(fields, "top", 0, 0, domain.MAX_REGIONS);
  if (top.err !== null) return { rows: null, err: top.err };

  const rows = registry.all().filter((territory) =>
    (terrain.value === "any" || territory.terrain === terrain.value) &&
    (owner.value === "any" || domain.ownerName(territory.owner) === owner.value) &&
    territory.value >= minValue.value && territory.defense <= maxDefense.value);
  const keyMap = {
    id: (territory) => territory.tid,
    value: (territory) => territory.value,
    defense: (territory) => territory.defense,
  };
  const primary = keyMap[sort.value];
  rows.sort((left, right) => {
    const delta = primary(left) - primary(right);
    if (delta !== 0) return order.value === "desc" ? -delta : delta;
    return left.tid - right.tid;
  });
  return { rows: top.value > 0 ? rows.slice(0, top.value) : rows, err: null };
}

function leaderboard(registry, limit) {
  const rows = registry.owned();
  rows.sort((left, right) => {
    if (left.value !== right.value) return right.value - left.value;
    return left.tid - right.tid;
  });
  return rows.slice(0, limit);
}

function filterLines(rows) {
  const lines = [`FILTER COUNT=${rows.length}`];
  for (const territory of rows) lines.push(domain.territoryToken(territory));
  let totalValue = 0;
  let totalDefense = 0;
  for (const territory of rows) {
    totalValue += territory.value;
    totalDefense += territory.defense;
  }
  lines.push(`TOTAL VALUE=${totalValue} DEFENSE=${totalDefense}`);
  return lines;
}

module.exports = { filterRegions, leaderboard, filterLines };
