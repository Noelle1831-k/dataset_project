"use strict";

const data = require("./store");

class History {
  constructor() {
    this.records = [];
  }
}

function recordAddProfile(journal, ident) {
  journal.records.push({ kind: "add_profile", id: ident });
}

function recordUpdateProfile(journal, ident, old) {
  journal.records.push({ kind: "update_profile", id: ident, old });
}

function recordDeleteProfile(journal, profile) {
  journal.records.push({ kind: "delete_profile", profile: Object.assign({}, profile) });
}

function recordNewRequest(journal, rid) {
  journal.records.push({ kind: "new_request", rid });
}

function recordResponse(journal, rid) {
  journal.records.push({ kind: "response", rid });
}

function recordMessage(journal, seq) {
  journal.records.push({ kind: "message", seq });
}

function applyInverse(state, record) {
  if (record.kind === "add_profile") {
    data.removeProfile(state, record.id);
  } else if (record.kind === "update_profile") {
    const profile = data.getProfile(state, record.id);
    if (profile !== undefined) {
      profile.field = record.old.field;
      profile.score = record.old.score;
      profile.cap = record.old.cap;
    }
  } else if (record.kind === "delete_profile") {
    const old = record.profile;
    data.addProfile(state, old.id, old.role, old.field, old.score, old.cap);
  } else if (record.kind === "new_request") {
    state.requests.delete(record.rid);
  } else if (record.kind === "response") {
    const req = data.getRequest(state, record.rid);
    if (req !== undefined) {
      req.status = "pending";
    }
  } else if (record.kind === "message") {
    data.removeMessage(state, record.seq);
  }
}

function undo(state, journal, amount) {
  let actual = 0;
  while (actual < amount && journal.records.length > 0) {
    const record = journal.records.pop();
    applyInverse(state, record);
    actual += 1;
  }
  return actual;
}

module.exports = {
  History,
  recordAddProfile,
  recordUpdateProfile,
  recordDeleteProfile,
  recordNewRequest,
  recordResponse,
  recordMessage,
  undo,
};
