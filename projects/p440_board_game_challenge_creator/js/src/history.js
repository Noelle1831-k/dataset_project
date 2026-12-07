"use strict";

const store = require("./store");
const { ParseError } = require("./parser");

function record(state, cid, kind, details) {
  let journal = state.history.get(cid);
  if (journal === undefined) {
    journal = [];
    state.history.set(cid, journal);
  }
  const action = Object.assign({ kind }, details || {});
  journal.push(action);
}

function hasHistory(state, cid) {
  const journal = state.history.get(cid);
  return journal !== undefined && journal.length > 0;
}

function undoLast(state, cid) {
  if (!hasHistory(state, cid)) {
    throw new ParseError("NO_UNDO");
  }
  const journal = state.history.get(cid);
  const action = journal.pop();
  const kind = action.kind;
  if (kind === "CREATE") {
    store.removeChallenge(state, cid);
  } else {
    const challenge = store.findChallenge(state, cid);
    if (challenge === undefined) {
      throw new ParseError("UNKNOWN_ID");
    }
    if (kind === "MISSION") {
      store.removeMission(challenge, action.mid);
    } else if (kind === "LIMIT") {
      challenge.budget = action.oldBudget;
    } else if (kind === "PLAY") {
      store.removePlay(challenge, action.pid);
    } else {
      throw new ParseError("BAD_ARGS");
    }
  }
  return kind;
}

module.exports = { record, hasHistory, undoLast };
