"use strict";

function createRegistry() {
  const state = { users: {}, nextPlan: 1 };

  function cloneUsers() {
    return JSON.parse(JSON.stringify(state.users));
  }

  function getUser(userId) {
    return Object.prototype.hasOwnProperty.call(state.users, userId) ? state.users[userId] : undefined;
  }

  function has(userId) {
    return Object.prototype.hasOwnProperty.call(state.users, userId);
  }

  function add(user) {
    state.users[user.userId] = user;
  }

  function remove(userId) {
    if (!has(userId)) {
      return false;
    }
    delete state.users[userId];
    return true;
  }

  function count() {
    return Object.keys(state.users).length;
  }

  function values() {
    return Object.keys(state.users).sort().map((key) => state.users[key]);
  }

  function allocatePlanId() {
    const planId = "P" + String(state.nextPlan).padStart(4, "0");
    state.nextPlan += 1;
    return planId;
  }

  function snapshot() {
    return { users: cloneUsers(), nextPlan: state.nextPlan };
  }

  function restore(snapshot) {
    state.users = JSON.parse(JSON.stringify(snapshot.users));
    state.nextPlan = snapshot.nextPlan;
  }

  function counters() {
    let totalDays = 0;
    let totalLoad = 0;
    for (const user of Object.values(state.users)) {
      if (user.plan) {
        totalDays += user.plan.sessions.length;
        totalLoad += user.plan.totalLoad;
      }
    }
    return { users: count(), totalDays, totalLoad };
  }

  return { getUser, has, add, remove, count, values, allocatePlanId,
    snapshot, restore, counters, peekNextPlan: () => state.nextPlan };
}

module.exports = { createRegistry };
