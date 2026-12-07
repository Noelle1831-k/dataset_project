"use strict";

function primaryValue(layer, sortKey) {
  if (sortKey === "id") return layer.layerId;
  return layer[sortKey];
}

function compareRows(left, right, sortKey, descending) {
  const a = primaryValue(left, sortKey);
  const b = primaryValue(right, sortKey);
  if (a !== b) {
    const ascending = a < b ? -1 : 1;
    return descending ? -ascending : ascending;
  }
  if (left.z !== right.z) return left.z - right.z;
  if (left.layerId !== right.layerId) return left.layerId < right.layerId ? -1 : 1;
  return 0;
}

function filterLayers(registry, minimum, maximum, zFilter, idFilter, sortKey, descending, limit) {
  const selected = [];
  for (const layer of registry.layers.values()) {
    if (layer.coverage < minimum || layer.coverage > maximum) continue;
    if (zFilter !== null && layer.z !== zFilter) continue;
    if (idFilter !== null && layer.layerId !== idFilter) continue;
    selected.push(layer);
  }
  selected.sort((left, right) => compareRows(left, right, sortKey, descending));
  const rows = selected.slice(0, limit);
  if (rows.length === 0) return ["EMPTY"];
  return rows.map((layer) => "MATCH id=" + layer.layerId + " coverage=" + layer.coverage
    + " z=" + layer.z);
}

function leaderboard(registry, topCount) {
  return Array.from(registry.layers.values()).sort((left, right) => {
    if (left.coverage !== right.coverage) return right.coverage - left.coverage;
    if (left.z !== right.z) return left.z - right.z;
    return left.layerId < right.layerId ? -1 : (left.layerId > right.layerId ? 1 : 0);
  }).slice(0, topCount);
}

module.exports = { filterLayers, leaderboard };
