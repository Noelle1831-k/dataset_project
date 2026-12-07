"use strict";

const { makeEvent, cloneEvent } = require("./domain");

function createRegistry() {
  const events = new Map();
  let sequence = 0;

  function get(eventId) {
    return events.get(eventId);
  }

  function has(eventId) {
    return events.has(eventId);
  }

  function create(eventId, capacity) {
    if (events.has(eventId)) return "ERR EXISTS";
    sequence += 1;
    events.set(eventId, makeEvent(eventId, capacity, sequence));
    return null;
  }

  function put(event) {
    events.set(event.id, cloneEvent(event));
  }

  function remove(eventId) {
    const event = events.get(eventId);
    events.delete(eventId);
    return event;
  }

  function allEvents() {
    return Array.from(events.values()).sort((left, right) => left.seq - right.seq);
  }

  return { get, has, create, put, remove, allEvents };
}

module.exports = { createRegistry };
