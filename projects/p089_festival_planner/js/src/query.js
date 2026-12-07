"use strict";

const { SLOT_COUNT } = require("./store");

function listLines(state, genre) {
  if (!state.initialized) {
    return ["ERR E_STATE"];
  }
  const rows = state.sortedBySlot(genre);
  const lines = ["LIST " + rows.length];
  for (let index = 0; index < rows.length; index += 1) {
    const booking = rows[index];
    lines.push("slot=" + booking.slot + " id=" + booking.id
      + " genre=" + booking.genre + " fee=" + booking.fee
      + " draw=" + booking.draw + " value=" + booking.value());
  }
  return lines;
}

function stateLine(state) {
  if (!state.initialized) {
    return "STATE initialized=0";
  }
  return "STATE initialized=1 day=" + state.day + " budget=" + state.budget
    + " price=" + state.priceCents + " rep=" + state.reputation
    + " bookings=" + state.count() + " tickets=" + state.tickets
    + " revenue_cents=" + state.revenueCents + " spent=" + state.spent
    + " slots=" + SLOT_COUNT;
}

function freeSlots(state) {
  const used = state.bookings.map((booking) => booking.slot);
  const free = [];
  for (let slot = 1; slot <= SLOT_COUNT; slot += 1) {
    if (!used.includes(slot)) {
      free.push(slot);
    }
  }
  return free;
}

function genreFilter(state, genre) {
  const rows = [];
  for (let index = 0; index < state.bookings.length; index += 1) {
    if (state.bookings[index].genre === genre) {
      rows.push(state.bookings[index]);
    }
  }
  return rows;
}

module.exports = { listLines, stateLine, freeSlots, genreFilter };
