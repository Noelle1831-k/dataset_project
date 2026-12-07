"use strict";

const { parseInteger } = require("./parser");

const METRICS = ["steps", "sleep", "calories", "stress", "score"];

function metricValue(record, metric) {
  if (metric === "score") {
    return record.score();
  }
  return record[metric];
}

function rankRows(records, limit, metric) {
  const rows = records.slice();
  rows.sort((left, right) => {
    const leftValue = metricValue(left, metric);
    const rightValue = metricValue(right, metric);
    if (leftValue !== rightValue) {
      return rightValue - leftValue;
    }
    return left.id - right.id;
  });
  const chosen = rows.slice(0, limit);
  const lines = ["RANK " + chosen.length];
  for (let index = 0; index < chosen.length; index += 1) {
    const record = chosen[index];
    lines.push("TOP " + (index + 1) + " " + record.id + " " +
      metricValue(record, metric));
  }
  return lines;
}

function cmdRank(state, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const limit = parseInteger(args[0]);
  if (limit === null || limit < 1 || limit > 1000000000) {
    return ["ERR ARG"];
  }
  const metric = args[1];
  if (METRICS.indexOf(metric) < 0) {
    return ["ERR ARG"];
  }
  return rankRows(state.allRecords(), limit, metric);
}

module.exports = { metricValue, rankRows, cmdRank };
