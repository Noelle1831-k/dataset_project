"use strict";

const { exactArity, parseInteger } = require("./parser");
const store = require("./store");

function push(state, action) {
  const log = state.actions;
  if (log.length >= store.MAX_ACTIONS) {
    log.shift();
  }
  log.push(action);
  return log.length;
}

function applyInverse(state, action) {
  const kind = action.kind;
  const eid = action.eid;
  const event = store.findEvent(state, eid);
  if (kind === "EVENT") {
    return store.removeEvent(state, eid);
  }
  if (event === null) {
    return false;
  }
  if (kind === "INVITE") {
    return store.removeGuest(event, action.guest);
  }
  if (kind === "RSVP") {
    const guest = store.findGuest(event, action.guest);
    if (guest === null) {
      return false;
    }
    guest.status = action.prevStatus;
    guest.party = action.prevParty;
    guest.ts = action.prevTs;
    return true;
  }
  return false;
}

function undo(state, count) {
  let done = 0;
  while (done < count && state.actions.length > 0) {
    const action = state.actions.pop();
    applyInverse(state, action);
    done += 1;
  }
  return done;
}

function handleUndo(state, parts) {
  if (!exactArity(parts, 2)) {
    return "ERR ARITY";
  }
  const count = parseInteger(parts[1], 1, 50);
  if (count === null) {
    return "ERR BAD_COUNT";
  }
  const done = undo(state, count);
  return "OK UNDO " + done;
}

module.exports = { push, applyInverse, undo, handleUndo };
