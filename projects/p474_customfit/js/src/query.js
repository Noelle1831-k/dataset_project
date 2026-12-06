"use strict";

const storelib = require("./store");

function categoryOf(store, eid) {
  const exercise = storelib.findExercise(store, eid);
  return exercise === null ? null : exercise.category;
}

function compareEid(left, right) {
  if (left === right) {
    return 0;
  }
  return left < right ? -1 : 1;
}

function listSessions(store, uid, category) {
  const chosen = [];
  let total = 0;
  for (const log of store.logs) {
    if (log.uid !== uid) {
      continue;
    }
    if (category !== "all" && categoryOf(store, log.eid) !== category) {
      continue;
    }
    chosen.push({ ...log });
    total += log.minutes;
  }
  chosen.sort((left, right) => {
    if (left.day !== right.day) {
      return right.day - left.day;
    }
    const byId = compareEid(left.eid, right.eid);
    if (byId !== 0) {
      return byId;
    }
    return left.minutes - right.minutes;
  });
  return { uid, category, items: chosen, total };
}

function collectForUser(store, uid) {
  const result = [];
  for (const log of store.logs) {
    if (log.uid === uid) {
      result.push({ ...log });
    }
  }
  return result;
}

module.exports = { categoryOf, listSessions, collectForUser };
