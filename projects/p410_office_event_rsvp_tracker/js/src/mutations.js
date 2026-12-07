"use strict";

const { exactArity, isNameToken, parseInteger, parseStatus } = require("./parser");
const store = require("./store");
const history = require("./history");

function validateEventArgs(parts) {
  const eid = parts[1];
  if (!isNameToken(eid, 16)) {
    return { code: "ERR BAD_ID", eid: null, name: null, capacity: 0, start: 0 };
  }
  const name = parts[2];
  if (!isNameToken(name, 24)) {
    return { code: "ERR BAD_NAME", eid: null, name: null, capacity: 0, start: 0 };
  }
  const capacity = parseInteger(parts[3], 1, 500);
  if (capacity === null) {
    return { code: "ERR BAD_CAPACITY", eid: null, name: null, capacity: 0, start: 0 };
  }
  const start = parseInteger(parts[4], 0, 1000000);
  if (start === null) {
    return { code: "ERR BAD_TIME", eid: null, name: null, capacity: 0, start: 0 };
  }
  return { code: null, eid, name, capacity, start };
}

function handleEvent(state, parts) {
  if (!exactArity(parts, 5)) {
    return "ERR ARITY";
  }
  const checked = validateEventArgs(parts);
  if (checked.code !== null) {
    return checked.code;
  }
  if (store.findEvent(state, checked.eid) !== null) {
    return "ERR DUP_EVENT";
  }
  if (state.events.size >= store.MAX_EVENTS) {
    return "ERR FULL";
  }
  const event = store.newEvent(checked.eid, checked.name, checked.capacity, checked.start);
  store.addEvent(state, event);
  history.push(state, { kind: "EVENT", eid: checked.eid });
  return "OK EVENT " + checked.eid + " " + checked.capacity + " " + checked.start;
}

function handleInvite(state, parts) {
  if (!exactArity(parts, 4)) {
    return "ERR ARITY";
  }
  const eid = parts[1];
  const gid = parts[2];
  if (!isNameToken(gid, 12)) {
    return "ERR BAD_ID";
  }
  const tier = parseInteger(parts[3], 1, 3);
  if (tier === null) {
    return "ERR BAD_TIER";
  }
  const event = store.findEvent(state, eid);
  if (event === null) {
    return "ERR NO_EVENT";
  }
  if (store.findGuest(event, gid) !== null) {
    return "ERR DUP_GUEST";
  }
  if (event.guests.size >= store.MAX_GUESTS) {
    return "ERR FULL";
  }
  const guest = store.newGuest(gid, tier);
  store.addGuest(event, guest);
  history.push(state, { kind: "INVITE", eid, guest: gid });
  return "OK INVITE " + eid + " " + gid + " " + tier;
}

function checkRsvp(parts) {
  const status = parseStatus(parts[3], false);
  if (status === null) {
    return { code: "ERR BAD_STATUS", status: null, party: 0, ts: 0 };
  }
  const party = parseInteger(parts[4], 1, 20);
  if (party === null) {
    return { code: "ERR BAD_PARTY", status: null, party: 0, ts: 0 };
  }
  const ts = parseInteger(parts[5], 0, 1000000);
  if (ts === null) {
    return { code: "ERR BAD_TIME", status: null, party: 0, ts: 0 };
  }
  return { code: null, status, party, ts };
}

function handleRsvp(state, parts) {
  if (!exactArity(parts, 6)) {
    return "ERR ARITY";
  }
  const checked = checkRsvp(parts);
  if (checked.code !== null) {
    return checked.code;
  }
  const eid = parts[1];
  const gid = parts[2];
  const event = store.findEvent(state, eid);
  if (event === null) {
    return "ERR NO_EVENT";
  }
  const guest = store.findGuest(event, gid);
  if (guest === null) {
    return "ERR NO_GUEST";
  }
  history.push(state, {
    kind: "RSVP",
    eid,
    guest: gid,
    prevStatus: guest.status,
    prevParty: guest.party,
    prevTs: guest.ts,
  });
  let stored = 0;
  if (checked.status !== "NO") {
    stored = checked.party;
  }
  guest.status = checked.status;
  guest.party = stored;
  guest.ts = checked.ts;
  return "OK RSVP " + eid + " " + gid + " " + checked.status + " " + stored;
}

module.exports = { handleEvent, handleInvite, handleRsvp, validateEventArgs, checkRsvp };
