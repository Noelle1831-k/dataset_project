"use strict";

const { cloneTrip } = require("./domain");

const ADD = "ADD";
const PATCH = "PATCH";
const DEL = "DEL";

function createJournal() {
  const entries = [];

  function makeEntry(kind, tripId, before, after) {
    return { kind, tripId, before, after };
  }

  function depth() {
    return entries.length;
  }

  function recordAdd(trip) {
    entries.push(makeEntry(ADD, trip.tripId, null, cloneTrip(trip)));
  }

  function recordPatch(before, after) {
    entries.push(makeEntry(PATCH, before.tripId, cloneTrip(before), cloneTrip(after)));
  }

  function recordDel(trip) {
    entries.push(makeEntry(DEL, trip.tripId, cloneTrip(trip), null));
  }

  function pop() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function peek() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1];
  }

  function clear() {
    entries.length = 0;
  }

  function kinds() {
    const parts = [];
    for (let i = 0; i < entries.length; i += 1) {
      parts.push(entries[i].kind);
    }
    return parts.join(",");
  }

  return { entries, depth, recordAdd, recordPatch, recordDel, pop, peek, clear, kinds };
}

module.exports = { ADD, PATCH, DEL, createJournal };
