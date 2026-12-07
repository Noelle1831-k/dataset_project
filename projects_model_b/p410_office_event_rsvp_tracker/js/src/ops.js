"use strict";

const { cloneEvent, confirmedFull } = require("./domain");

function createOperationEngine(registry) {
  function createEvent(eventId, capacity) {
    return { code: registry.create(eventId, capacity), snapshot: null };
  }

  function applyRsvp(eventId, guest, status) {
    const event = registry.get(eventId);
    if (!event) return { code: "ERR NOT_FOUND", snapshot: null };
    const snapshot = cloneEvent(event);
    const previous = event.guests.get(guest);
    if (status === "yes" && previous !== "yes" && confirmedFull(event)) {
      return { code: "ERR FULL", snapshot: null };
    }
    event.guests.set(guest, status);
    return { code: null, snapshot };
  }

  function cancelRsvp(eventId, guest) {
    const event = registry.get(eventId);
    if (!event || !event.guests.has(guest)) {
      return { code: "ERR NOT_FOUND", snapshot: null };
    }
    const snapshot = cloneEvent(event);
    event.guests.delete(guest);
    return { code: null, snapshot };
  }

  return { registry, createEvent, applyRsvp, cancelRsvp };
}

module.exports = { createOperationEngine };
