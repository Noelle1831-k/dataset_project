"use strict";

const { ParseError, parseInteger, parseId } = require("./parser");
const store = require("./store");

const METRICS = ["energy", "mass", "speed"];

function metricValue(body, metric) {
  if (metric === "energy") {
    return body.energy();
  }
  if (metric === "mass") {
    return body.mass;
  }
  return body.speed2();
}

function compareId(left, right) {
  if (left.bodyId < right.bodyId) {
    return -1;
  }
  if (left.bodyId > right.bodyId) {
    return 1;
  }
  return 0;
}

function handleRank(tokens, environments) {
  if (tokens.length !== 3) {
    throw new ParseError("SYNTAX");
  }
  const env = store.getEnvironment(environments, parseId(tokens[0]));
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  const metric = tokens[1];
  if (!METRICS.includes(metric)) {
    throw new ParseError("SYNTAX");
  }
  const limit = parseInteger(tokens[2], 1, 200);
  const bodies = env.bodyList();
  bodies.sort((left, right) => {
    const difference = metricValue(right, metric) - metricValue(left, metric);
    return difference !== 0 ? difference : compareId(left, right);
  });
  const selected = bodies.slice(0, limit);
  const lines = selected.map((body, index) =>
    "RANK " + (index + 1) + " " + body.bodyId + " " + metricValue(body, metric));
  lines.push("END " + lines.length);
  return lines;
}

module.exports = { METRICS, metricValue, handleRank };
