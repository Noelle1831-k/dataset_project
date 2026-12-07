"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function createChallenge(state, tokens) {
  parser.needCount(tokens, 9);
  const cid = parser.parseId(tokens[1]);
  const name = tokens[2];
  if (name === "" || name.length > 24) {
    throw new parser.ParseError("BAD_ARGS");
  }
  const minp = parser.parseInt(tokens[3], 1, 8);
  const maxp = parser.parseInt(tokens[4], 1, 8);
  if (minp > maxp) {
    throw new parser.ParseError("RANGE");
  }
  const difficulty = parser.parseInt(tokens[5], 1, 5);
  const mode = tokens[6];
  if (mode !== "SCORE" && mode !== "MISSIONS") {
    throw new parser.ParseError("BAD_MODE");
  }
  const target = parser.parseInt(tokens[7], 1, 1000000);
  const budget = parser.parseInt(tokens[8], 0, 1000000);
  if (store.findChallenge(state, cid) !== undefined) {
    throw new parser.ParseError("DUP_ID");
  }
  const challenge = store.makeChallenge(cid, name, minp, maxp, difficulty, mode, target, budget);
  store.putChallenge(state, challenge);
  history.record(state, cid, "CREATE");
  return ["OK CREATED " + cid];
}

function addMission(state, tokens) {
  parser.needCount(tokens, 6);
  const cid = parser.parseId(tokens[1]);
  const challenge = store.findChallenge(state, cid);
  if (challenge === undefined) {
    throw new parser.ParseError("UNKNOWN_ID");
  }
  const mid = parser.parseId(tokens[2]);
  const points = parser.parseInt(tokens[3], 0, 100000);
  const cost = parser.parseInt(tokens[4], 0, 100000);
  const required = parser.parseFlag(tokens[5]);
  if (challenge.missions.has(mid)) {
    throw new parser.ParseError("DUP_MISSION");
  }
  if (required === 1 && store.playCount(challenge) > 0) {
    throw new parser.ParseError("LATE_REQUIRED");
  }
  store.putMission(challenge, { id: mid, points, cost, required });
  history.record(state, cid, "MISSION", { mid });
  return ["OK MISSION " + cid + " " + mid];
}

function setLimit(state, tokens) {
  parser.needCount(tokens, 3);
  const cid = parser.parseId(tokens[1]);
  const challenge = store.findChallenge(state, cid);
  if (challenge === undefined) {
    throw new parser.ParseError("UNKNOWN_ID");
  }
  const budget = parser.parseInt(tokens[2], 0, 1000000);
  const oldBudget = challenge.budget;
  challenge.budget = budget;
  history.record(state, cid, "LIMIT", { oldBudget });
  return ["OK LIMIT " + cid + " " + budget];
}

function addPlay(state, tokens) {
  parser.needCount(tokens, 6);
  const cid = parser.parseId(tokens[1]);
  const challenge = store.findChallenge(state, cid);
  if (challenge === undefined) {
    throw new parser.ParseError("UNKNOWN_ID");
  }
  const pid = parser.parseId(tokens[2]);
  const raw = parser.parseInt(tokens[3], 0, 1000000);
  const extra = parser.parseInt(tokens[4], 0, 1000000);
  const claims = parser.parseClaimList(tokens[5], challenge.missions);
  if (challenge.plays.has(pid)) {
    throw new parser.ParseError("DUP_PLAYER");
  }
  let bonus = 0;
  let missionCost = 0;
  for (let i = 0; i < claims.length; i += 1) {
    const mission = challenge.missions.get(claims[i]);
    bonus += mission.points;
    missionCost += mission.cost;
  }
  const total = raw + bonus;
  const spend = extra + missionCost;
  let valid = 1;
  if (spend > challenge.budget || total < challenge.target) {
    valid = 0;
  }
  if (challenge.mode === "MISSIONS") {
    for (let i = 0; i < challenge.missionOrder.length; i += 1) {
      const mid = challenge.missionOrder[i];
      if (challenge.missions.get(mid).required === 1 && claims.indexOf(mid) < 0) {
        valid = 0;
      }
    }
  }
  const play = { pid, raw, bonus, total, extra, missionCost, spend, valid, claims };
  store.putPlay(challenge, play);
  history.record(state, cid, "PLAY", { pid });
  return ["OK PLAY " + pid + " " + total + " " + spend + " " + valid];
}

module.exports = { createChallenge, addMission, setLimit, addPlay };
