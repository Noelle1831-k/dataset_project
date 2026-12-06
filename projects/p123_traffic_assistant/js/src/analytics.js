"use strict";

const { sortedRoads } = require("./store");

const CONGESTED_FLOW = 7000;

function networkStats(state) {
  const rows = sortedRoads(state);
  if (rows.length === 0) {
    return "STATS 0 0 0 0 0 -";
  }
  let totalFlow = 0;
  let totalAccidents = 0;
  let totalQuality = 0;
  let congested = 0;
  let busiestId = rows[0].id;
  let busiestFlow = rows[0].flow;
  for (const road of rows) {
    totalFlow += road.flow;
    totalAccidents += road.accident;
    totalQuality += road.quality;
    if (road.flow >= CONGESTED_FLOW) {
      congested += 1;
    }
    if (road.flow > busiestFlow) {
      busiestFlow = road.flow;
      busiestId = road.id;
    }
  }
  const average = Math.floor(totalQuality / rows.length);
  return "STATS " + [
    String(rows.length), String(totalFlow), String(totalAccidents),
    String(average), String(congested), busiestId,
  ].join(" ");
}

function commandStats(state, args) {
  if (args.length > 0) {
    return ["ERR ARGS"];
  }
  return [networkStats(state)];
}

module.exports = { CONGESTED_FLOW, networkStats, commandStats };
