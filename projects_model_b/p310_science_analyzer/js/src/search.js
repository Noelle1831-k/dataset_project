"use strict";

const {
  LexError, ensureKeys, parseChoice, parseIdentifier, parseInteger
} = require("./lexer");
const { ORDER_CHOICES, metricValue } = require("./domain");

function compareIds(left, right) {
  if (left.sampleId < right.sampleId) return -1;
  if (left.sampleId > right.sampleId) return 1;
  return 0;
}

function compareOrder(order, left, right) {
  let primary = 0;
  if (order === "value_asc") primary = left.value - right.value;
  else if (order === "value_desc") primary = right.value - left.value;
  else if (order === "score_asc") primary = left.score - right.score;
  else if (order === "score_desc") primary = right.score - left.score;
  if (primary !== 0) return primary;
  return compareIds(left, right);
}

function selectGroup(registry, pairs) {
  ensureKeys(pairs, [], ["group"]);
  if (pairs.group === undefined) return { group: "ALL", items: registry.allSamples() };
  const group = parseIdentifier(pairs.group, 24);
  return {
    group,
    items: registry.allSamples().filter((sample) => sample.group === group)
  };
}

function filterRequest(registry, pairs) {
  ensureKeys(pairs, [], ["group", "min", "max", "order", "limit"]);
  const low = parseInteger(pairs.min === undefined ? "-1000000" : pairs.min, -1000000, 1000000);
  const high = parseInteger(pairs.max === undefined ? "1000000" : pairs.max, -1000000, 1000000);
  if (low > high) throw new LexError("ARG");
  const order = parseChoice(pairs.order, ORDER_CHOICES, "id_asc");
  const limit = parseInteger(pairs.limit === undefined ? "1000" : pairs.limit, 0, 1000);
  const group = pairs.group === undefined ? undefined : parseIdentifier(pairs.group, 24);
  const selected = registry.allSamples().filter((sample) => {
    return (group === undefined || sample.group === group) &&
      low <= sample.value && sample.value <= high;
  });
  selected.sort((left, right) => compareOrder(order, left, right));
  return selected.slice(0, limit);
}

function leaderboardRequest(registry, pairs) {
  ensureKeys(pairs, ["top"], ["group", "metric"]);
  const top = parseInteger(pairs.top, 1, 1000);
  const metric = parseChoice(pairs.metric, ["score", "value", "weight"], "score");
  const group = pairs.group === undefined ? undefined : parseIdentifier(pairs.group, 24);
  const selected = registry.allSamples().filter((sample) => group === undefined || sample.group === group);
  selected.sort((left, right) => {
    const primary = metricValue(right, metric) - metricValue(left, metric);
    return primary !== 0 ? primary : compareIds(left, right);
  });
  return { metric, items: selected.slice(0, top) };
}

module.exports = { selectGroup, filterRequest, leaderboardRequest, compareOrder, compareIds };
