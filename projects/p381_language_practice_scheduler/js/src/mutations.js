"use strict";

const { MAX_LOGGED, buildSession } = require("./store");

function applyAdd(store, payload) {
  if (store.has(payload.sid)) {
    return { error: "ERR DUP", message: null, record: null };
  }
  const session = buildSession(payload);
  store.put(session);
  return {
    error: null,
    message: "OK ADD " + payload.sid,
    record: { op: "ADD", sid: payload.sid },
  };
}

function applyLog(store, payload) {
  const session = store.get(payload.sid);
  if (session === undefined) {
    return { error: "ERR NOTFOUND", message: null, record: null };
  }
  const room = MAX_LOGGED - session.logged;
  const delta = payload.minutes < room ? payload.minutes : room;
  session.logged += delta;
  return {
    error: null,
    message: "OK LOG " + payload.sid + " " + session.logged,
    record: { op: "LOG", sid: payload.sid, delta },
  };
}

function applyUpd(store, payload) {
  const session = store.get(payload.sid);
  if (session === undefined) {
    return { error: "ERR NOTFOUND", message: null, record: null };
  }
  const record = {
    op: "UPD",
    sid: payload.sid,
    minutes: session.minutes,
    priority: session.priority,
  };
  session.minutes = payload.minutes;
  session.priority = payload.priority;
  return {
    error: null,
    message: "OK UPD " + payload.sid + " " + payload.minutes + " " + payload.priority,
    record,
  };
}

function applyDel(store, payload) {
  const session = store.get(payload.sid);
  if (session === undefined) {
    return { error: "ERR NOTFOUND", message: null, record: null };
  }
  store.drop(payload.sid);
  return {
    error: null,
    message: "OK DEL " + payload.sid,
    record: { op: "DEL", sid: payload.sid, session: session.snapshot() },
  };
}

function dispatchMutation(store, command, payload) {
  if (command === "ADD") {
    return applyAdd(store, payload);
  }
  if (command === "LOG") {
    return applyLog(store, payload);
  }
  if (command === "UPD") {
    return applyUpd(store, payload);
  }
  return applyDel(store, payload);
}

module.exports = { applyAdd, applyLog, applyUpd, applyDel, dispatchMutation };
