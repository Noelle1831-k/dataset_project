"use strict";

const { sightingValue } = require("./domain");

const SORT_FIELDS = ["id", "value", "count", "species"];

function primaryKey(item, sortKey) {
  if (sortKey === "value") return sightingValue(item.species, item.count, item.distance);
  if (sortKey === "count") return item.count;
  if (sortKey === "species") return item.species;
  return item.id;
}

function compareItems(left, right, sortKey, order) {
  const a = primaryKey(left, sortKey);
  const b = primaryKey(right, sortKey);
  if (a !== b) {
    if (order === "desc") return a > b ? -1 : 1;
    return a < b ? -1 : 1;
  }
  if (left.id !== right.id) return left.id < right.id ? -1 : 1;
  return 0;
}

function sortSightings(items, sortKey = "id", order = "asc") {
  const ordered = items.slice();
  for (let position = 1; position < ordered.length; position += 1) {
    const current = ordered[position];
    let scan = position - 1;
    while (scan >= 0 && compareItems(ordered[scan], current, sortKey, order) > 0) {
      ordered[scan + 1] = ordered[scan];
      scan -= 1;
    }
    ordered[scan + 1] = current;
  }
  return ordered;
}

function selectSightings(items, criteria = {}) {
  const species = criteria.species === undefined ? null : criteria.species;
  const zone = criteria.zone === undefined ? null : criteria.zone;
  const minCount = criteria.minCount || 0;
  const minValue = criteria.minValue || 0;
  const sortKey = criteria.sortKey || "id";
  const order = criteria.order || "asc";
  const selected = [];
  for (const item of items) {
    if (species !== null && item.species !== species) continue;
    if (zone !== null && item.zone !== zone) continue;
    const value = sightingValue(item.species, item.count, item.distance);
    if (item.count < minCount || value < minValue) continue;
    selected.push(item);
  }
  const ordered = sortSightings(selected, sortKey, order);
  return criteria.limit === null || criteria.limit === undefined
    ? ordered
    : ordered.slice(0, criteria.limit);
}

module.exports = { SORT_FIELDS, primaryKey, compareItems, sortSightings, selectSightings };
