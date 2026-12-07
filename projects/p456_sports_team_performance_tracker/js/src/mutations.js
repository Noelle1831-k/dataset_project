"use strict";

const parser = require("./parser");

const STAT_MAX = 10000;
const POSS_MAX = 10000;

function checkStats(args, start) {
  const values = [];
  for (let i = start; i < args.length; i += 1) {
    const parsed = parser.parseIntStrict(args[i]);
    if (!parsed.ok) {
      return { code: "ERR BAD_ARG", values: [] };
    }
    values.push(parsed.value);
  }
  if (values.length !== 4) {
    return { code: "ERR USAGE", values: [] };
  }
  const goals = values[0];
  const assists = values[1];
  const shots = values[2];
  const poss = values[3];
  if (goals < 0 || goals > STAT_MAX) {
    return { code: "ERR BAD_STAT", values: [] };
  }
  if (assists < 0 || assists > STAT_MAX) {
    return { code: "ERR BAD_STAT", values: [] };
  }
  if (shots < 0 || shots > STAT_MAX) {
    return { code: "ERR BAD_STAT", values: [] };
  }
  if (poss < 0 || poss > POSS_MAX) {
    return { code: "ERR BAD_POSS", values: [] };
  }
  return { code: null, values };
}

function applyTeam(st, hist, args) {
  if (args.length !== 2) {
    return "ERR USAGE";
  }
  const tid = args[0];
  const name = args[1];
  if (!parser.validId(tid)) {
    return "ERR BAD_ID";
  }
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  if (st.findTeam(tid) !== null) {
    return "ERR DUP_TEAM";
  }
  if (!st.addTeam(tid, name)) {
    return "ERR CAPACITY";
  }
  hist.record({ kind: "team", tid });
  return "OK TEAM " + tid;
}

function applyGame(st, hist, args) {
  if (args.length !== 6) {
    return "ERR USAGE";
  }
  const gid = args[0];
  const tid = args[1];
  if (!parser.validId(gid)) {
    return "ERR BAD_ID";
  }
  if (!parser.validId(tid)) {
    return "ERR BAD_ID";
  }
  const checked = checkStats(args, 2);
  if (checked.code !== null) {
    return checked.code;
  }
  const goals = checked.values[0];
  const assists = checked.values[1];
  const shots = checked.values[2];
  const poss = checked.values[3];
  if (st.findTeam(tid) === null) {
    return "ERR NO_TEAM";
  }
  if (st.findGame(gid) !== null) {
    return "ERR DUP_GAME";
  }
  if (!st.addGame(gid, tid, goals, assists, shots, poss)) {
    return "ERR CAPACITY";
  }
  hist.record({ kind: "game", gid });
  return "OK GAME " + gid;
}

function applyUpdate(st, hist, args) {
  if (args.length !== 5) {
    return "ERR USAGE";
  }
  const gid = args[0];
  if (!parser.validId(gid)) {
    return "ERR BAD_ID";
  }
  const checked = checkStats(args, 1);
  if (checked.code !== null) {
    return checked.code;
  }
  const game = st.findGame(gid);
  if (game === null) {
    return "ERR NO_GAME";
  }
  hist.record({
    kind: "update",
    gid,
    goals: game.goals,
    assists: game.assists,
    shots: game.shots,
    poss: game.poss,
  });
  game.goals = checked.values[0];
  game.assists = checked.values[1];
  game.shots = checked.values[2];
  game.poss = checked.values[3];
  return "OK UPDATE " + gid;
}

function applyDel(st, hist, args) {
  if (args.length !== 1) {
    return "ERR USAGE";
  }
  const gid = args[0];
  if (!parser.validId(gid)) {
    return "ERR BAD_ID";
  }
  const game = st.findGame(gid);
  if (game === null) {
    return "ERR NO_GAME";
  }
  hist.record({
    kind: "del",
    gid,
    tid: game.tid,
    goals: game.goals,
    assists: game.assists,
    shots: game.shots,
    poss: game.poss,
  });
  st.removeGame(gid);
  return "OK DEL " + gid;
}

module.exports = { applyDel, applyGame, applyTeam, applyUpdate, checkStats };
