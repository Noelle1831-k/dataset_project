"use strict";

function makeState() {
  return { challenges: new Map(), history: new Map() };
}

function makeChallenge(cid, name, minp, maxp, difficulty, mode, target, budget) {
  return {
    id: cid,
    name,
    minp,
    maxp,
    difficulty,
    mode,
    target,
    budget,
    missions: new Map(),
    missionOrder: [],
    plays: new Map(),
    playOrder: [],
  };
}

function putChallenge(state, challenge) {
  const cid = challenge.id;
  if (state.challenges.has(cid)) {
    throw new Error("DUP_ID");
  }
  state.challenges.set(cid, challenge);
  state.history.set(cid, []);
}

function findChallenge(state, cid) {
  return state.challenges.get(cid);
}

function requireChallenge(state, cid) {
  const challenge = findChallenge(state, cid);
  if (challenge === undefined) {
    throw new Error("UNKNOWN_ID");
  }
  return challenge;
}

function putMission(challenge, mission) {
  const mid = mission.id;
  if (challenge.missions.has(mid)) {
    throw new Error("DUP_MISSION");
  }
  challenge.missions.set(mid, mission);
  challenge.missionOrder.push(mid);
}

function putPlay(challenge, play) {
  const pid = play.pid;
  if (challenge.plays.has(pid)) {
    throw new Error("DUP_PLAYER");
  }
  challenge.plays.set(pid, play);
  challenge.playOrder.push(pid);
}

function removeChallenge(state, cid) {
  state.challenges.delete(cid);
  state.history.delete(cid);
}

function removeMission(challenge, mid) {
  challenge.missions.delete(mid);
  const index = challenge.missionOrder.indexOf(mid);
  if (index >= 0) {
    challenge.missionOrder.splice(index, 1);
  }
}

function removePlay(challenge, pid) {
  challenge.plays.delete(pid);
  const index = challenge.playOrder.indexOf(pid);
  if (index >= 0) {
    challenge.playOrder.splice(index, 1);
  }
}

function playCount(challenge) {
  return challenge.playOrder.length;
}

module.exports = {
  makeState,
  makeChallenge,
  putChallenge,
  findChallenge,
  requireChallenge,
  putMission,
  putPlay,
  removeChallenge,
  removeMission,
  removePlay,
  playCount,
};
