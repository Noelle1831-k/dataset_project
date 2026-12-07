const { err, inRange, toInt, validToken } = require("./parser");
const {
  MAX_POINTS,
  MAX_RISK,
  MAX_TARGET,
  MAX_TURNS,
  copyPlay,
  makePlay,
} = require("./store");

function doInit(st, fields) {
  if (fields.length !== 4) {
    return err("SYNTAX");
  }
  const name = fields[1];
  if (!validToken(name)) {
    return err("TOKEN");
  }
  const target = toInt(fields[2]);
  if (target.bad !== null) {
    return target.bad;
  }
  if (!inRange(target.value, 0, MAX_TARGET)) {
    return err("RANGE");
  }
  const turns = toInt(fields[3]);
  if (turns.bad !== null) {
    return turns.bad;
  }
  if (!inRange(turns.value, 1, MAX_TURNS)) {
    return err("RANGE");
  }
  if (st.active) {
    return err("INIT");
  }
  st.init(name, target.value, turns.value);
  return "OK INIT " + name + " " + target.value + " " + turns.value;
}

function doAdd(st, hist, fields) {
  if (fields.length !== 5) {
    return err("SYNTAX");
  }
  const pid = fields[1];
  const name = fields[2];
  if (!validToken(pid) || !validToken(name)) {
    return err("TOKEN");
  }
  const points = toInt(fields[3]);
  if (points.bad !== null) {
    return points.bad;
  }
  if (!inRange(points.value, -MAX_POINTS, MAX_POINTS)) {
    return err("RANGE");
  }
  const risk = toInt(fields[4]);
  if (risk.bad !== null) {
    return risk.bad;
  }
  if (!inRange(risk.value, 0, MAX_RISK)) {
    return err("RANGE");
  }
  if (st.has(pid)) {
    return err("DUP");
  }
  if (st.atCapacity()) {
    return err("CAP");
  }
  const turn = st.nextTurn();
  const play = makePlay(pid, name, points.value, risk.value, turn);
  st.insert(play);
  hist.record("ADD", play);
  return "OK ADD " + pid + " " + turn;
}

function doUpd(st, hist, fields) {
  if (fields.length !== 4) {
    return err("SYNTAX");
  }
  const pid = fields[1];
  if (!validToken(pid)) {
    return err("TOKEN");
  }
  const points = toInt(fields[2]);
  if (points.bad !== null) {
    return points.bad;
  }
  if (!inRange(points.value, -MAX_POINTS, MAX_POINTS)) {
    return err("RANGE");
  }
  const risk = toInt(fields[3]);
  if (risk.bad !== null) {
    return risk.bad;
  }
  if (!inRange(risk.value, 0, MAX_RISK)) {
    return err("RANGE");
  }
  const idx = st.indexOf(pid);
  if (idx < 0) {
    return err("NOT_FOUND");
  }
  hist.record("UPD", copyPlay(st.plays[idx]));
  st.plays[idx].points = points.value;
  st.plays[idx].risk = risk.value;
  return "OK UPD " + pid;
}

function doDel(st, hist, fields) {
  if (fields.length !== 2) {
    return err("SYNTAX");
  }
  const pid = fields[1];
  if (!validToken(pid)) {
    return err("TOKEN");
  }
  const idx = st.indexOf(pid);
  if (idx < 0) {
    return err("NOT_FOUND");
  }
  hist.record("DEL", copyPlay(st.plays[idx]));
  st.removeAt(idx);
  return "OK DEL " + pid;
}

module.exports = { doInit, doAdd, doUpd, doDel };
