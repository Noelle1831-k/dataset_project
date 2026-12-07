"use strict";

const MAX_EVENTS = 100;
const MAX_GUESTS = 300;
const MAX_ACTIONS = 1600;

function newState() {
  return { events: new Map(), actions: [] };
}

function newEvent(eid, name, capacity, start) {
  return { id: eid, name, capacity, start, guests: new Map() };
}

function newGuest(gid, tier) {
  return { id: gid, tier, status: "PENDING", party: 0, ts: -1 };
}

function eventCount(state) {
  return state.events.size;
}

function findEvent(state, eid) {
  const event = state.events.get(eid);
  if (event === undefined) {
    return null;
  }
  return event;
}

function findGuest(event, gid) {
  if (event === null) {
    return null;
  }
  const guest = event.guests.get(gid);
  if (guest === undefined) {
    return null;
  }
  return guest;
}

function addEvent(state, event) {
  if (state.events.size >= MAX_EVENTS) {
    return false;
  }
  state.events.set(event.id, event);
  return true;
}

function removeEvent(state, eid) {
  if (state.events.has(eid)) {
    state.events.delete(eid);
    return true;
  }
  return false;
}

function addGuest(event, guest) {
  if (event.guests.size >= MAX_GUESTS) {
    return false;
  }
  event.guests.set(guest.id, guest);
  return true;
}

function removeGuest(event, gid) {
  if (event.guests.has(gid)) {
    event.guests.delete(gid);
    return true;
  }
  return false;
}

function guestList(event) {
  return Array.from(event.guests.values());
}

module.exports = {
  MAX_EVENTS,
  MAX_GUESTS,
  MAX_ACTIONS,
  newState,
  newEvent,
  newGuest,
  eventCount,
  findEvent,
  findGuest,
  addEvent,
  removeEvent,
  addGuest,
  removeGuest,
  guestList,
};
