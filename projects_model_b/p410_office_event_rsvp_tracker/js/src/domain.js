"use strict";

const STATUS_RANK = { no: 0, wait: 1, yes: 2 };
const MAX_CAPACITY = 100000;
const MAX_ROLLBACK = 200;

function makeEvent(eventId, capacity, sequence) {
  return { id: eventId, capacity, seq: sequence, guests: new Map() };
}

function cloneEvent(event) {
  if (!event) return null;
  return {
    id: event.id,
    capacity: event.capacity,
    seq: event.seq,
    guests: new Map(event.guests),
  };
}

function reservationCounts(event) {
  let yes = 0;
  let no = 0;
  let wait = 0;
  for (const status of event.guests.values()) {
    if (status === "yes") yes += 1;
    else if (status === "no") no += 1;
    else wait += 1;
  }
  return { yes, no, wait, total: event.guests.size };
}

function rateBp(numerator, denominator) {
  return denominator <= 0 ? 0 : Math.floor((numerator * 10000) / denominator);
}

function confirmedFull(event) {
  return reservationCounts(event).yes >= event.capacity;
}

module.exports = { STATUS_RANK, MAX_CAPACITY, MAX_ROLLBACK, makeEvent, cloneEvent,
  reservationCounts, rateBp, confirmedFull };
