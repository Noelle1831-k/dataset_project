const { err, inRange, parseStrictInt, upper } = require("./parser");

const MODES = ["POINTS", "SCORE", "RISK"];

function metric(play, mode) {
  if (mode === "SCORE") {
    return play.points * 10 - play.risk * 3;
  }
  if (mode === "RISK") {
    return play.risk;
  }
  return play.points;
}

function compare(a, b, mode) {
  const left = metric(a, mode);
  const right = metric(b, mode);
  if (left !== right) {
    return mode === "RISK" ? left - right : right - left;
  }
  if (a.turn !== b.turn) {
    return a.turn - b.turn;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function rank(store, mode, limit) {
  const ranked = store.plays.slice();
  ranked.sort((a, b) => compare(a, b, mode));
  if (limit < ranked.length) {
    return ranked.slice(0, limit);
  }
  return ranked;
}

function render(rows, mode) {
  const lines = ["T " + rows.length];
  let pos = 1;
  for (const play of rows) {
    lines.push(pos + " " + play.id + " " + play.name + " " + play.points
      + " " + play.risk + " " + play.turn + " " + metric(play, mode));
    pos += 1;
  }
  return lines;
}

function doTop(store, fields) {
  if (fields.length !== 3) {
    return [err("SYNTAX")];
  }
  const limit = parseStrictInt(fields[1]);
  if (limit === null) {
    return [err("ARG")];
  }
  if (!inRange(limit, 1, 1000)) {
    return [err("RANGE")];
  }
  const mode = upper(fields[2]);
  if (MODES.indexOf(mode) < 0) {
    return [err("MODE")];
  }
  return render(rank(store, mode, limit), mode);
}

module.exports = { MODES, metric, compare, rank, render, doTop };
