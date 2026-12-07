"use strict";

const parser = require("./parser");
const store = require("./store");

function doStats(state, fields) {
  if (fields.length > 2) {
    return ["ERR ARG"];
  }
  let team = null;
  if (fields.length === 2) {
    if (!parser.validIdent(fields[1])) {
      return ["ERR ARG"];
    }
    team = fields[1];
  }
  const ids = store.playerIds(state, team);
  const points = [];
  let totalPoints = 0;
  let totalMinutes = 0;
  let totalAssists = 0;
  for (let i = 0; i < ids.length; i += 1) {
    const player = state.players[ids[i]];
    const keys = Object.keys(player.recs);
    for (let j = 0; j < keys.length; j += 1) {
      const rec = player.recs[keys[j]];
      points.push(rec.points);
      totalPoints += rec.points;
      totalMinutes += rec.minutes;
      totalAssists += rec.assists;
    }
  }
  const records = points.length;
  let mean = 0;
  let median = 0;
  let high = 0;
  let low = 0;
  if (records > 0) {
    mean = Math.floor(totalPoints / records);
    points.sort((left, right) => left - right);
    median = points[Math.floor((records - 1) / 2)];
    high = points[records - 1];
    low = points[0];
  }
  const line = "STATS " + ids.length + " " + records + " " + totalPoints + " " +
    totalMinutes + " " + totalAssists + " " + mean + " " + median + " " + high + " " + low;
  return [line];
}

module.exports = { doStats };
