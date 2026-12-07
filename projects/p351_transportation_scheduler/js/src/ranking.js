const { modeRank } = require("./parser");
const { select } = require("./query");
const { effectiveTime } = require("./store");

function score(route, effective) {
  return effective * 1000 + route.cost;
}

function compareRoutes(left, right) {
  const leftEffective = effectiveTime(left);
  const rightEffective = effectiveTime(right);
  const leftScore = score(left, leftEffective);
  const rightScore = score(right, rightEffective);
  if (leftScore !== rightScore) {
    return leftScore - rightScore;
  }
  const leftMode = modeRank(left.mode);
  const rightMode = modeRank(right.mode);
  if (leftMode !== rightMode) {
    return leftMode - rightMode;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function optionLine(position, route) {
  const effective = effectiveTime(route);
  const value = score(route, effective);
  let text = "OPTION " + String(position) + " " + route.id;
  text += " " + route.mode + " " + String(effective);
  text += " " + String(route.cost) + " " + String(value);
  return text;
}

function top(store, origin, destination, maxCost, limit) {
  const candidates = select(store, origin, destination, maxCost);
  const ordered = candidates.slice();
  ordered.sort(compareRoutes);
  const result = [];
  let index = 0;
  while (index < ordered.length && index < limit) {
    result.push(ordered[index]);
    index += 1;
  }
  return result;
}

module.exports = { score, compareRoutes, optionLine, top };
