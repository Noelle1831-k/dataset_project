"use strict";

const FILTERS = ["all", "alive", "dead", "elite", "boss", "grunt"];
const SORTS = ["id", "hp", "bounty"];

function selectRows(registry, mode) {
  // Resolve a predicate to a detached row list.
  if (mode === "all") return registry.roster().slice();
  if (mode === "alive") return registry.alive();
  if (mode === "dead") return registry.dead();
  return registry.alive().filter((enemy) => enemy.kind === mode);
}

function renderEnemy(enemy) {
  return `ENEMY id=${enemy.eid} kind=${enemy.kind} hp=${enemy.hp} max=${enemy.maxHp} pos=${enemy.x},${enemy.y} bounty=${enemy.bounty} status=${enemy.status}`;
}

function runQuery(state, registry, pairs, decodeInt, validateKeys) {
  // Apply filter, stable multi-key ordering and an optional top-K limit.
  if (!state.initialized) return { ok: false, code: "NOT_INIT", lines: [] };
  if (!validateKeys(pairs, [], ["filter", "sort", "limit", "order"])) {
    return { ok: false, code: "SYNTAX", lines: [] };
  }
  const mode = (pairs.filter === undefined ? "all" : pairs.filter).toLowerCase();
  const sortKey = (pairs.sort === undefined ? "id" : pairs.sort).toLowerCase();
  const order = (pairs.order === undefined ? "asc" : pairs.order).toLowerCase();
  const limit = decodeInt(pairs.limit === undefined ? "0" : pairs.limit, 0, 20);
  if (!FILTERS.includes(mode) || !SORTS.includes(sortKey) || !["asc", "desc"].includes(order) || limit === null) {
    return { ok: false, code: "RANGE", lines: [] };
  }
  const rows = selectRows(registry, mode);
  rows.sort((left, right) => left.eid - right.eid);
  if (sortKey !== "id") {
    rows.sort((left, right) => (order === "desc" ? right[sortKey] - left[sortKey] : left[sortKey] - right[sortKey]));
  } else if (order === "desc") {
    rows.sort((left, right) => right.eid - left.eid);
  }
  const matched = rows.length;
  const shown = limit > 0 ? rows.slice(0, limit) : rows;
  const lines = [`OK QUERY matched=${matched} shown=${shown.length}`];
  for (const enemy of shown) lines.push(renderEnemy(enemy));
  lines.push("END QUERY");
  return { ok: true, code: "", lines };
}

module.exports = { runQuery, renderEnemy };
