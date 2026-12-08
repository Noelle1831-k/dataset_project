"use strict";

const domain = require("./domain");
const lex = require("./lexer");

const SORT_KEYS = ["bytes", "files", "depth", "path", "id"];
const ORDER_KEYS = ["asc", "desc"];

function parseCriteria(pairs) {
  const crit = {
    tier: pairs.tier === undefined ? null : lex.toTier(pairs.tier),
    status: pairs.status === undefined ? null : lex.toStatus(pairs.status),
    minBytes: lex.toInt(pairs.min_bytes === undefined ? "0" : pairs.min_bytes,
      "min_bytes", 0, lex.BYTES_MAX),
    maxBytes: lex.toInt(pairs.max_bytes === undefined ? String(lex.BYTES_MAX) : pairs.max_bytes,
      "max_bytes", 0, lex.BYTES_MAX),
    depth: pairs.depth === undefined ? null : lex.toInt(pairs.depth, "depth", 0, lex.DEPTH_MAX),
    sort: lex.toChoice(pairs.sort === undefined ? "bytes" : pairs.sort, "sort", SORT_KEYS),
    order: lex.toChoice(pairs.order === undefined ? "desc" : pairs.order, "order", ORDER_KEYS),
    limit: lex.toInt(pairs.limit === undefined ? "5" : pairs.limit, "limit", 1, lex.LIMIT_MAX),
  };
  if (crit.minBytes > crit.maxBytes) {
    throw new lex.ParseError("RANGE", "min_bytes exceeds max_bytes");
  }
  return crit;
}

function matches(entity, crit) {
  if (crit.tier !== null && entity.tier !== crit.tier) return false;
  if (crit.status !== null && entity.status !== crit.status) return false;
  if (crit.depth !== null && entity.depth !== crit.depth) return false;
  if (entity.bytes < crit.minBytes || entity.bytes > crit.maxBytes) return false;
  return true;
}

function primaryKey(entity, sortKey) {
  if (sortKey === "bytes") return entity.bytes;
  if (sortKey === "files") return entity.files;
  if (sortKey === "depth") return entity.depth;
  if (sortKey === "path") return entity.path;
  return entity.id;
}

function orderRows(entities, sortKey, order) {
  const direction = order === "desc" ? -1 : 1;
  return entities.slice().sort((left, right) => {
    const a = primaryKey(left, sortKey);
    const b = primaryKey(right, sortKey);
    if (a < b) return -direction;
    if (a > b) return direction;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
}

function filterEntities(registry, pairs) {
  const crit = parseCriteria(pairs);
  const ranked = orderRows(registry.sortedEntities().filter((ent) => matches(ent, crit)),
    crit.sort, crit.order);
  const total = ranked.reduce((acc, ent) => acc + ent.bytes, 0);
  const rows = ranked.slice(0, crit.limit).map((ent, index) => ({ rank: index + 1, entity: ent }));
  return { rows: rows, count: ranked.length, total: total };
}

function ancestors(registry) {
  return orderRows(registry.sortedEntities(), "bytes", "desc");
}

function rankOf(registry, id) {
  const ranked = ancestors(registry);
  for (let index = 0; index < ranked.length; index += 1) {
    if (ranked[index].id === id) {
      return { rank: index + 1, of: ranked.length };
    }
  }
  throw new lex.ParseError("NOT_FOUND", "unknown id");
}

function archivedCount(registry) {
  return registry.sortedEntities().filter((ent) => domain.isArchived(ent)).length;
}

module.exports = { ancestors, archivedCount, filterEntities, orderRows, parseCriteria, rankOf };
