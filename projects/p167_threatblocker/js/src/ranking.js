"use strict";

function rankKey(rule) {
  return [-rule.risk(), rule.rid];
}

function compareRanked(left, right) {
  if (left[0] !== right[0]) {
    return left[0] - right[0];
  }
  return left[1] - right[1];
}

function sortByRisk(store) {
  const rows = store.ordered();
  const keyed = rows.map((rule) => [rule, rankKey(rule)]);
  keyed.sort((left, right) => compareRanked(left[1], right[1]));
  const result = [];
  for (const pair of keyed) {
    result.push(pair[0]);
  }
  return result;
}

function topRules(store, k) {
  if (k === null || k <= 0) {
    return "ERR BAD_K";
  }
  const ranked = sortByRisk(store);
  const limit = k > ranked.length ? ranked.length : k;
  const parts = ["TOP", String(limit)];
  for (let index = 0; index < limit; index += 1) {
    const rule = ranked[index];
    parts.push(rule.rid + ":" + rule.name + ":" + rule.risk());
  }
  return parts.join(" ");
}

function positionOf(store, rid) {
  const ranked = sortByRisk(store);
  let index = 0;
  while (index < ranked.length) {
    if (ranked[index].rid === rid) {
      return index + 1;
    }
    index += 1;
  }
  return 0;
}

module.exports = { rankKey, sortByRisk, topRules, positionOf };
