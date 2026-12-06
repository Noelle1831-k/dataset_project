"use strict";

const parser = require("./parser");
const store = require("./store");

function matches(profile, role, field, minimum) {
  if (role !== "*" && profile.role !== role) {
    return false;
  }
  if (field !== "*" && profile.field !== field) {
    return false;
  }
  if (profile.score < minimum) {
    return false;
  }
  return true;
}

function search(state, role, field, minimum) {
  const rows = [];
  for (const profile of state.profiles.values()) {
    if (matches(profile, role, field, minimum)) {
      rows.push(profile);
    }
  }
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return parser.compareIdent(left.id, right.id);
  });
  const lines = ["RESULTS " + String(rows.length)];
  for (const profile of rows) {
    const accepted = store.acceptedFor(state, profile.id);
    lines.push(profile.id + " " + profile.role + " " + profile.field + " " +
               String(profile.score) + " " + String(profile.cap) + " " +
               String(accepted));
  }
  return lines.join("\n");
}

function runSearch(state, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const role = args[0];
  const field = args[1];
  if (role !== "*" && !parser.isRole(role)) {
    return "ERR ROLE";
  }
  if (field !== "*" && !parser.isField(field)) {
    return "ERR FIELD";
  }
  const minimum = parser.inRange(args[2], 0, 100);
  if (minimum === null) {
    return "ERR SCORE";
  }
  return search(state, role, field, minimum);
}

function inbox(state, ident) {
  const rows = [];
  for (const msg of state.messages.values()) {
    if (msg.receiver === ident) {
      rows.push(msg);
    }
  }
  rows.sort((left, right) => left.seq - right.seq);
  const lines = ["INBOX " + String(rows.length)];
  for (const msg of rows) {
    lines.push("m" + String(msg.seq) + " " + msg.sender + " " + msg.text);
  }
  return lines.join("\n");
}

function runInbox(state, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const ident = args[0];
  if (!parser.isIdent(ident)) {
    return "ERR ID";
  }
  if (store.getProfile(state, ident) === undefined) {
    return "ERR NOUSER";
  }
  return inbox(state, ident);
}

module.exports = {
  matches,
  search,
  runSearch,
  inbox,
  runInbox,
};
