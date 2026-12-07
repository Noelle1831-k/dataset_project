"use strict";

const query = require("./query");
const { DAY_CAPACITY } = require("./store");

function medianOf(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function daysRequired(total) {
  return Math.floor((total + DAY_CAPACITY - 1) / DAY_CAPACITY);
}

function statsLines(items) {
  const count = items.length;
  if (count === 0) {
    return ["STATS 0 0 0 0", "PRIO 0 0 0 0 0", "CAP 0 none 0", "LOAD 0 0"];
  }
  const total = query.sumDurations(items);
  const mean = Math.floor(total / count);
  const median = medianOf(query.sortedDurations(items));
  const counts = query.priorityCounts(items);
  const days = daysRequired(total);
  const load = query.classifyLoad(items);
  const tight = query.tightestSlack(items);
  const lines = [];
  lines.push("STATS " + count + " " + total + " " + mean + " " + median);
  lines.push("PRIO " + counts[0] + " " + counts[1] + " " + counts[2] + " " + counts[3] + " " + counts[4]);
  lines.push("CAP " + days + " " + tight.bestId + " " + tight.bestSlack);
  lines.push("LOAD " + load.heavy + " " + load.urgent);
  return lines;
}

module.exports = { medianOf, daysRequired, statsLines };
