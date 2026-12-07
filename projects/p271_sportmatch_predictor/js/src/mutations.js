"use strict";

const { argCount, isId, parseNonneg } = require("./parser");
const { makeFixture, makeTeam } = require("./store");
const { distribution, max3, pickOutcome, skillScore } = require("./analytics");

function cmdTeam(tokens, store, hist) {
  if (!argCount(tokens, 7)) {
    return ["ERR ARG_COUNT"];
  }
  const tid = tokens[1];
  const sport = tokens[2];
  if (!isId(tid) || !isId(sport)) {
    return ["ERR BAD_ID"];
  }
  const nums = [];
  for (let i = 3; i < 8; i += 1) {
    const value = parseNonneg(tokens[i]);
    if (value === null) {
      return ["ERR BAD_INT"];
    }
    nums.push(value);
  }
  const fresh = makeTeam(sport, nums[0], nums[1], nums[2], nums[3], nums[4]);
  if (store.teamExists(tid)) {
    const previous = store.snapshotTeam(tid);
    store.teams[tid] = fresh;
    hist.record("TEAM_UPDATE", tid, previous);
    return ["OK TEAM " + tid + " UPDATE"];
  }
  store.teams[tid] = fresh;
  hist.record("TEAM_NEW", tid, null);
  return ["OK TEAM " + tid + " NEW"];
}

function cmdFixture(tokens, store, hist) {
  if (!argCount(tokens, 3)) {
    return ["ERR ARG_COUNT"];
  }
  const fid = tokens[1];
  const home = tokens[2];
  const away = tokens[3];
  if (!isId(fid) || !isId(home) || !isId(away)) {
    return ["ERR BAD_ID"];
  }
  if (store.fixtureExists(fid)) {
    return ["ERR DUP_FIXTURE"];
  }
  if (!store.teamExists(home) || !store.teamExists(away)) {
    return ["ERR NO_TEAM"];
  }
  if (home === away) {
    return ["ERR SAME_TEAM"];
  }
  if (store.teams[home].sport !== store.teams[away].sport) {
    return ["ERR SPORT_MISMATCH"];
  }
  store.seq += 1;
  store.fixtures[fid] = makeFixture(home, away, store.teams[home].sport, store.seq);
  hist.record("FIXTURE", fid, null);
  return ["OK FIXTURE " + fid];
}

function cmdPredict(tokens, store, hist) {
  if (!argCount(tokens, 1)) {
    return ["ERR ARG_COUNT"];
  }
  const fid = tokens[1];
  if (!isId(fid)) {
    return ["ERR BAD_ID"];
  }
  if (!store.fixtureExists(fid)) {
    return ["ERR NO_FIXTURE"];
  }
  const fixture = store.fixtures[fid];
  if (fixture.hasPred) {
    return ["ERR DUP_PREDICT"];
  }
  const parts = distribution(store, fid);
  const pHome = parts[0];
  const pDraw = parts[1];
  const pAway = parts[2];
  const pick = pickOutcome(pHome, pDraw, pAway);
  fixture.hasPred = true;
  fixture.ph = pHome;
  fixture.pd = pDraw;
  fixture.pa = pAway;
  fixture.pick = pick;
  hist.record("PREDICT", fid, null);
  const conf = max3(pHome, pDraw, pAway);
  return ["PREDICT " + fid + " " + pHome + " " + pDraw + " " + pAway + " " + pick + " " + conf];
}

function cmdEval(tokens, store, hist) {
  if (!argCount(tokens, 3)) {
    return ["ERR ARG_COUNT"];
  }
  const fid = tokens[1];
  if (!isId(fid)) {
    return ["ERR BAD_ID"];
  }
  const homeScore = parseNonneg(tokens[2]);
  const awayScore = parseNonneg(tokens[3]);
  if (homeScore === null || awayScore === null) {
    return ["ERR BAD_INT"];
  }
  if (!store.fixtureExists(fid)) {
    return ["ERR NO_FIXTURE"];
  }
  const fixture = store.fixtures[fid];
  if (!fixture.hasPred) {
    return ["ERR NO_PREDICT"];
  }
  if (fixture.evaluated) {
    return ["ERR DUP_EVAL"];
  }
  let actual = "AWAY";
  if (homeScore > awayScore) {
    actual = "HOME";
  } else if (homeScore === awayScore) {
    actual = "DRAW";
  }
  const skill = skillScore(fixture.ph, fixture.pd, fixture.pa, actual);
  fixture.evaluated = true;
  fixture.actual = actual;
  fixture.skill = skill;
  hist.record("EVAL", fid, null);
  const correct = fixture.pick === actual ? 1 : 0;
  return ["EVAL " + fid + " " + actual + " " + correct + " " + skill];
}

module.exports = { cmdTeam, cmdFixture, cmdPredict, cmdEval };
