"use strict";

const parser = require("./parser");
const store = require("./store");

const METRICS = ["points", "minutes", "assists", "eff"];

function playerTotals(player) {
  let totalPoints = 0;
  let totalMinutes = 0;
  let totalAssists = 0;
  const keys = Object.keys(player.recs);
  for (let i = 0; i < keys.length; i += 1) {
    const rec = player.recs[keys[i]];
    totalPoints += rec.points;
    totalMinutes += rec.minutes;
    totalAssists += rec.assists;
  }
  const efficiency = totalPoints * 2 + totalAssists * 3 + Math.floor(totalMinutes / 10);
  return {
    points: totalPoints,
    minutes: totalMinutes,
    assists: totalAssists,
    eff: efficiency,
  };
}

function doRank(state, fields) {
  if (fields.length !== 3) {
    return ["ERR ARG"];
  }
  const metric = fields[1];
  if (METRICS.indexOf(metric) < 0) {
    return ["ERR METRIC"];
  }
  const k = parser.parseInteger(fields[2], 1, 100000);
  if (k === null) {
    return ["ERR ARG"];
  }
  const entries = [];
  const ids = store.playerIds(state, null);
  for (let i = 0; i < ids.length; i += 1) {
    const totals = playerTotals(state.players[ids[i]]);
    entries.push({ value: totals[metric], pid: ids[i] });
  }
  entries.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.pid - right.pid;
  });
  const shown = Math.min(k, entries.length);
  const lines = ["RANK " + shown];
  for (let i = 0; i < shown; i += 1) {
    lines.push("R " + (i + 1) + " " + entries[i].pid + " " + entries[i].value);
  }
  return lines;
}

module.exports = { METRICS, playerTotals, doRank };
