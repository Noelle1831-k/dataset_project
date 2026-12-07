"use strict";

const { LEVELS, ZONES, KINDS, DomainError, utilization,
  congestionLevel } = require("./domain");
const { decodeUint, rejectExtra } = require("./lexer");

function renderAsset(asset) {
  const util = utilization(asset);
  return `ASSET id=${asset.ident} kind=${asset.kind} zone=${asset.zone} ` +
    `flow=${asset.flow} capacity=${asset.capacity} util=${util}`;
}

function compareId(left, right) {
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function sortAssets(assets, sortKey, order) {
  if (sortKey === "id") {
    const ordered = assets.slice().sort(compareId);
    return order === "desc" ? ordered.reverse() : ordered;
  }
  const ordered = assets.slice().sort((left, right) => {
    const delta = order === "desc" ? utilization(right) - utilization(left) :
      utilization(left) - utilization(right);
    return delta === 0 ? compareId(left, right) : delta;
  });
  return ordered;
}

function handleFilter(registry, fields) {
  rejectExtra(fields, ["kind", "zone", "level", "min_util", "max_util",
    "sort", "order", "k"]);
  const kind = fields.kind;
  const zone = fields.zone;
  const level = fields.level;
  if (kind !== undefined && !KINDS.includes(kind)) throw new DomainError("ARG");
  if (zone !== undefined && !ZONES.includes(zone)) throw new DomainError("ARG");
  if (level !== undefined && !LEVELS.includes(level)) throw new DomainError("ARG");
  const minimum = fields.min_util === undefined ? undefined :
    decodeUint(fields.min_util);
  const maximum = fields.max_util === undefined ? undefined :
    decodeUint(fields.max_util);
  if (minimum !== undefined && maximum !== undefined && minimum > maximum) {
    throw new DomainError("ARG");
  }
  const sortKey = fields.sort === undefined ? "id" : fields.sort;
  const order = fields.order === undefined ? "asc" : fields.order;
  if (!["id", "util"].includes(sortKey) || !["asc", "desc"].includes(order)) {
    throw new DomainError("ARG");
  }
  const limit = fields.k === undefined ? undefined : decodeUint(fields.k, 1000);

  let matched = [];
  for (const asset of registry.sortedAssets()) {
    const util = utilization(asset);
    if (kind !== undefined && asset.kind !== kind) continue;
    if (zone !== undefined && asset.zone !== zone) continue;
    if (level !== undefined && congestionLevel(util) !== level) continue;
    if (minimum !== undefined && util < minimum) continue;
    if (maximum !== undefined && util > maximum) continue;
    matched.push(asset);
  }
  const ordered = sortAssets(matched, sortKey, order);
  const shown = limit === undefined ? ordered : ordered.slice(0, limit);
  const lines = [`FILTER matched=${matched.length} shown=${shown.length}`];
  for (const asset of shown) lines.push(renderAsset(asset));
  return lines;
}

module.exports = { renderAsset, sortAssets, handleFilter };
