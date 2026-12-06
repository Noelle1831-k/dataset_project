"use strict";

const { User, SCORE_MIN, SCORE_MAX, SCORE_READY } = require("./store");

const ERR_DUP_USER = "ERR DUP_USER";
const ERR_NO_USER = "ERR NO_USER";

function clampScore(value) {
  if (value < SCORE_MIN) {
    return SCORE_MIN;
  }
  if (value > SCORE_MAX) {
    return SCORE_MAX;
  }
  return value;
}

function createUser(store, history, uid, name) {
  if (store.find(uid) !== null) {
    return ERR_DUP_USER;
  }
  const user = new User(uid, name);
  store.insert(user);
  history.record(uid, null);
  return null;
}

function applyScore(store, history, uid, skill, delta) {
  const user = store.find(uid);
  if (user === null) {
    return { err: ERR_NO_USER, value: 0 };
  }
  history.record(uid, user.clone());
  const next = clampScore(user.scores[skill] + delta);
  user.scores[skill] = next;
  return { err: null, value: next };
}

function applyLog(store, history, uid, skill, minutes) {
  const user = store.find(uid);
  if (user === null) {
    return { err: ERR_NO_USER, value: 0 };
  }
  history.record(uid, user.clone());
  const gain = Math.floor(minutes / 10);
  const next = clampScore(user.scores[skill] + gain);
  user.scores[skill] = next;
  user.xp += minutes;
  user.minutes += minutes;
  return { err: null, value: next };
}

function setGoal(store, history, uid, skill, target) {
  const user = store.find(uid);
  if (user === null) {
    return ERR_NO_USER;
  }
  history.record(uid, user.clone());
  user.goals[skill] = target;
  return null;
}

function deleteUser(store, history, uid) {
  const user = store.find(uid);
  if (user === null) {
    return { err: ERR_NO_USER, name: "" };
  }
  history.record(uid, user.clone());
  const name = user.name;
  store.drop(uid);
  return { err: null, name };
}

function goalReady(user, skill) {
  if (user.goals[skill] <= 0) {
    return false;
  }
  return user.scores[skill] >= user.goals[skill];
}

function readyCount(user) {
  let hits = 0;
  for (let skill = 0; skill < 3; skill += 1) {
    if (goalReady(user, skill)) {
      hits += 1;
    }
  }
  return hits;
}

function isActive(user, skill) {
  return user.scores[skill] >= SCORE_READY;
}

module.exports = {
  ERR_DUP_USER,
  ERR_NO_USER,
  clampScore,
  createUser,
  applyScore,
  applyLog,
  setGoal,
  deleteUser,
  goalReady,
  readyCount,
  isActive,
};
