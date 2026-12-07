"use strict";

function matchingSources(records, filters) {
  const selected = [];
  for (const source of records) {
    if (filters.category !== undefined && source.category.toLowerCase() !== filters.category.toLowerCase()) {
      continue;
    }
    if (filters.minQuality !== undefined && source.quality < filters.minQuality) {
      continue;
    }
    if (filters.maxPages !== undefined && source.pages > filters.maxPages) {
      continue;
    }
    selected.push(source);
  }
  return selected;
}

function compareSources(left, right, field, order) {
  let first;
  let second;
  if (field === "pages") {
    first = left.pages;
    second = right.pages;
  } else if (field === "quality") {
    first = left.quality;
    second = right.quality;
  } else if (field === "title") {
    first = left.title.toLowerCase();
    second = right.title.toLowerCase();
  } else if (field === "category") {
    first = left.category.toLowerCase();
    second = right.category.toLowerCase();
  } else {
    first = left.id.toLowerCase();
    second = right.id.toLowerCase();
  }
  if (first !== second) {
    let result = first < second ? -1 : 1;
    if (order === "desc") {
      result = -result;
    }
    return result;
  }
  if (field === "id") {
    return 0;
  }
  const leftId = left.id.toLowerCase();
  const rightId = right.id.toLowerCase();
  if (leftId === rightId) {
    return 0;
  }
  return leftId < rightId ? -1 : 1;
}

function orderedSources(records, sortField, order, limit) {
  const ranked = records.slice().sort((a, b) => compareSources(a, b, sortField, order));
  if (limit !== null) {
    return ranked.slice(0, limit);
  }
  return ranked;
}

function searchSources(records, filters, sortField = "id", order = "asc", limit = null) {
  return orderedSources(matchingSources(records, filters), sortField, order, limit);
}

module.exports = { matchingSources, compareSources, orderedSources, searchSources };
