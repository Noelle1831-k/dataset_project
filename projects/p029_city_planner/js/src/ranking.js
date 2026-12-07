"use strict";

const analytics = require("./analytics");
const { formatErr, joinFields, parseIntStrict, parseType } = require("./parser");
const { buildingDistance, roadDistances } = require("./store");
const { selectByType } = require("./query");

function scorePair(city, dist, item) {
  const distance = buildingDistance(city, dist, item);
  const served = distance >= 0 && distance <= analytics.SERVED_RANGE ? 1 : 0;
  return [item, analytics.contribution(item, served)];
}

function orderPairs(pairs) {
  pairs.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0].id - right[0].id;
  });
  return pairs;
}

function doRank(city, tokens) {
  if (tokens.length < 1 || tokens.length > 2) {
    return formatErr("ARGS");
  }
  let limit = parseIntStrict(tokens[0]);
  if (limit === null) {
    return formatErr("ARGS");
  }
  if (limit <= 0) {
    return formatErr("RANGE");
  }
  let btype = -1;
  if (tokens.length === 2) {
    btype = parseType(tokens[1]);
    if (btype < 0) {
      return formatErr("TYPE");
    }
  }
  const picked = selectByType(city, btype);
  const dist = roadDistances(city);
  const pairs = [];
  for (let i = 0; i < picked.length; i += 1) {
    pairs.push(scorePair(city, dist, picked[i]));
  }
  orderPairs(pairs);
  if (limit > pairs.length) {
    limit = pairs.length;
  }
  const lines = ["RANK " + String(limit)];
  let position = 1;
  for (let i = 0; i < limit; i += 1) {
    const item = pairs[i][0];
    const value = pairs[i][1];
    const text = "#" + String(position) + " " + String(item.id) + " "
      + analytics.typeLabel(item.type) + " VAL " + String(value);
    lines.push(text);
    position = position + 1;
  }
  return lines.join("\n");
}

module.exports = { scorePair, orderPairs, doRank };
