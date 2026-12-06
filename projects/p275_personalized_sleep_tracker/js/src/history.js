"use strict";

const { MAX_HIST, copyLog, readField, writeField } = require("./store");

const KIND_CREATE = 1;
const KIND_DELETE = 2;
const KIND_UPDATE = 3;
const OP_NAMES = { 1: "CREATE", 2: "DELETE", 3: "UPDATE" };

function record(user, action) {
  user.hist.push(action);
  if (user.hist.length > MAX_HIST) {
    user.hist.shift();
  }
}

function revert(user, action) {
  if (action.kind === KIND_CREATE) {
    const index = user.indexOf(action.lid);
    if (index >= 0) {
      user.logs.splice(index, 1);
    }
    return true;
  }
  if (action.kind === KIND_DELETE) {
    if (action.snap === null) {
      return false;
    }
    user.logs.push(copyLog(action.snap));
    return true;
  }
  const log = user.findLog(action.lid);
  if (log === null || action.snap === null) {
    return false;
  }
  if (action.field === 6) {
    log.date = action.snap.date;
  } else {
    writeField(log, action.field, readField(action.snap, action.field));
  }
  return true;
}

function handleUndo(world, toks) {
  if (toks.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    console.log("ERR NOENT");
    return;
  }
  if (user.hist.length === 0) {
    console.log("ERR EMPTY");
    return;
  }
  const action = user.hist.pop();
  if (!revert(user, action)) {
    console.log("ERR EMPTY");
    return;
  }
  console.log("OK UNDO " + OP_NAMES[action.kind]);
}

module.exports = { KIND_CREATE, KIND_DELETE, KIND_UPDATE, record, revert, handleUndo };
