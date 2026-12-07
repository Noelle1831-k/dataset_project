const { err, inRange, toInt } = require("./parser");
const { MAX_POINTS, MAX_RISK } = require("./store");

function matches(play, low, high, maxRisk) {
  if (play.points < low) {
    return false;
  }
  if (play.points > high) {
    return false;
  }
  if (play.risk > maxRisk) {
    return false;
  }
  return true;
}

function select(store, low, high, maxRisk) {
  const hits = [];
  for (const play of store.plays) {
    if (matches(play, low, high, maxRisk)) {
      hits.push(play);
    }
  }
  return hits;
}

function render(rows) {
  const lines = ["Q " + rows.length];
  for (const play of rows) {
    lines.push(play.id + " " + play.name + " " + play.points + " "
      + play.risk + " " + play.turn);
  }
  return lines;
}

function doQuery(store, fields) {
  if (fields.length !== 4) {
    return [err("SYNTAX")];
  }
  const low = toInt(fields[1]);
  if (low.bad !== null) {
    return [low.bad];
  }
  const high = toInt(fields[2]);
  if (high.bad !== null) {
    return [high.bad];
  }
  const maxRisk = toInt(fields[3]);
  if (maxRisk.bad !== null) {
    return [maxRisk.bad];
  }
  if (!inRange(low.value, -MAX_POINTS, MAX_POINTS)) {
    return [err("RANGE")];
  }
  if (!inRange(high.value, -MAX_POINTS, MAX_POINTS)) {
    return [err("RANGE")];
  }
  if (!inRange(maxRisk.value, 0, MAX_RISK)) {
    return [err("RANGE")];
  }
  const rows = select(store, low.value, high.value, maxRisk.value);
  rows.sort((a, b) => (a.id < b.id ? -1 : (a.id > b.id ? 1 : 0)));
  return render(rows);
}

module.exports = { matches, select, render, doQuery };
