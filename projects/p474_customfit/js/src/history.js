"use strict";

const storelib = require("./store");

const PROFILE = "PROFILE";
const ADD = "ADD";
const LOG = "LOG";

function recordProfile(store, uid, existed, oldProfile) {
  store.history.push({
    kind: PROFILE,
    uid,
    existed,
    old: oldProfile === null ? null : { ...oldProfile },
  });
}

function recordAdd(store, eid) {
  store.history.push({ kind: ADD, eid });
}

function recordLog(store, log) {
  store.history.push({ kind: LOG, log: { ...log } });
}

function undoLast(store) {
  if (store.history.length === 0) {
    return [null, "NO_HISTORY"];
  }
  const entry = store.history.pop();
  if (entry.kind === PROFILE) {
    if (entry.existed) {
      store.profiles.set(entry.uid, { ...entry.old });
    } else {
      store.profiles.delete(entry.uid);
    }
    return [PROFILE, null];
  }
  if (entry.kind === ADD) {
    store.exercises.delete(entry.eid);
    return [ADD, null];
  }
  if (entry.kind === LOG) {
    storelib.removeMatchingLog(store, entry.log);
    return [LOG, null];
  }
  return [null, "NO_HISTORY"];
}

module.exports = { PROFILE, ADD, LOG, recordProfile, recordAdd, recordLog, undoLast };
