"use strict";

function createRegistry() {
  const events = Object.create(null);

  return {
    contains(eventId) {
      return Object.prototype.hasOwnProperty.call(events, eventId);
    },
    get(eventId) {
      return this.contains(eventId) ? events[eventId] : null;
    },
    add(event) {
      events[event.id] = event;
    },
    replace(event) {
      events[event.id] = event;
    },
    remove(eventId) {
      if (!this.contains(eventId)) {
        return null;
      }
      const event = events[eventId];
      delete events[eventId];
      return event;
    },
    ordered() {
      return Object.keys(events)
        .map((key) => events[key])
        .sort((left, right) => left.id - right.id);
    },
    count() {
      return Object.keys(events).length;
    },
    totalBeats() {
      return this.ordered().reduce((total, event) => total + event.beats, 0);
    },
    snapshot() {
      return Object.assign(Object.create(null), events);
    },
    restore(snapshot) {
      for (const key of Object.keys(events)) {
        delete events[key];
      }
      Object.assign(events, snapshot);
    },
  };
}

module.exports = { createRegistry };
