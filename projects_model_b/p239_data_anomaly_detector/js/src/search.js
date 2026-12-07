const { LexError, allowKeys, decodeInt } = require("./lexer");
const metrics = require("./metrics");
const FILTERS = ["all", "flagged", "clean"];
const SORTS = ["id", "name", "baseline", "points", "anomalies", "score"];
const ORDERS = ["asc", "desc"];

function parseQuery(pairs) {
  allowKeys(pairs, [], ["filter", "sort", "order", "limit"]);
  const mode = pairs.filter === undefined ? "all" : pairs.filter;
  const sortKey = pairs.sort === undefined ? "id" : pairs.sort;
  const order = pairs.order === undefined ? "asc" : pairs.order;
  const limit = pairs.limit === undefined ? 100 : decodeInt(pairs.limit, 1, 100);
  if (!FILTERS.includes(mode) || !SORTS.includes(sortKey) || !ORDERS.includes(order)) throw new LexError("BAD_ARG");
  return { mode, sortKey, order, limit };
}

function primary(entity, sortKey) {
  if (sortKey === "id") return entity.ident;
  if (sortKey === "name") return entity.name;
  if (sortKey === "baseline") return entity.baseline;
  if (sortKey === "points") return entity.points.length;
  if (sortKey === "anomalies") return entity.anomalyCount();
  return metrics.entityScore(entity);
}

function compare(left, right, sortKey, order) {
  const lv = primary(left, sortKey);
  const rv = primary(right, sortKey);
  let result = lv < rv ? -1 : lv > rv ? 1 : 0;
  if (result === 0 && sortKey !== "id") return left.ident < right.ident ? -1 : 1;
  return order === "desc" ? -result : result;
}

function matches(entity, mode) {
  const flagged = entity.anomalyCount() > 0;
  if (mode === "flagged") return flagged;
  if (mode === "clean") return !flagged;
  return true;
}

function listEntities(registry, pairs) {
  const query = parseQuery(pairs);
  const rows = registry.ordered().filter((entity) => matches(entity, query.mode));
  rows.sort((left, right) => compare(left, right, query.sortKey, query.order));
  const selected = rows.slice(0, query.limit);
  const lines = ["OK LIST n=" + selected.length];
  for (const entity of selected) lines.push(metrics.renderItem(entity));
  return lines;
}

module.exports = { parseQuery, listEntities, primary, compare };
