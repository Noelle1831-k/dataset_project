"use strict";

// Stateful command engine with a closure-owned hotel state.
const { Status, ROOM_TYPES, ROOM_CAPACITY, createState, inventory,
  buildBooking, JOURNAL_LIMIT } = require("./domain");
const { decodeId, decodeInt, requireFields, clamping } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { usedRooms } = require("./search");

function createOperationEngine() {
  let state = createState();
  const journal = createJournal();

  function initialize(fields) {
    let cash;
    let rooms;
    let staff;
    try {
      [cash, rooms, staff] = requireFields(fields, ["cash", "rooms", "staff"]);
      cash = decodeInt(cash, 0, 1000000000, "cash");
      rooms = decodeInt(rooms, 1, 500, "rooms");
      staff = decodeInt(staff, 1, 200, "staff");
    } catch (error) {
      return "ERR BAD_ARG";
    }
    state = createState(true, cash, rooms, staff);
    journal.clear();
    return `OK hotel=open cash=${cash} rooms=${rooms} staff=${staff}`;
  }

  function book(fields) {
    if (!state.initialized) {
      return "ERR EMPTY";
    }
    let bookingId;
    let kind;
    let nights;
    let guests;
    let rate;
    try {
      [bookingId, kind, nights, guests, rate] = requireFields(
        fields, ["id", "type", "nights", "guests", "rate"]);
      bookingId = decodeId(bookingId);
      nights = decodeInt(nights, 1, 30, "nights");
      guests = decodeInt(guests, 1, 4, "guests");
      rate = decodeInt(rate, 1, 1000000, "rate");
    } catch (error) {
      return "ERR BAD_ARG";
    }
    if (!ROOM_TYPES.includes(kind)) {
      return "ERR BAD_ARG";
    }
    const registry = createRegistry(state.records);
    if (registry.contains(bookingId)) {
      return "ERR DUPLICATE";
    }
    if (guests > ROOM_CAPACITY[kind]) {
      return "ERR BAD_ARG";
    }
    if (usedRooms(state, kind) >= inventory(state.rooms)[kind]) {
      return "ERR FULL";
    }
    let booking;
    try {
      booking = buildBooking(bookingId, kind, nights, guests, rate);
    } catch (error) {
      return "ERR BAD_ARG";
    }
    journal.capture(state);
    registry.append(booking);
    return (`OK booking=${bookingId} type=${kind} nights=${nights} ` +
      `guests=${guests} rate=${rate}`);
  }

  function modify(fields) {
    if (!state.initialized) {
      return "ERR EMPTY";
    }
    let bookingId;
    let nights;
    let guests;
    let rate;
    try {
      [bookingId, nights, guests, rate] = requireFields(
        fields, ["id", "nights", "guests", "rate"]);
      bookingId = decodeId(bookingId);
      nights = decodeInt(nights, 1, 30, "nights");
      guests = decodeInt(guests, 1, 4, "guests");
      rate = decodeInt(rate, 1, 1000000, "rate");
    } catch (error) {
      return "ERR BAD_ARG";
    }
    const record = createRegistry(state.records).find(bookingId);
    if (record === undefined) {
      return "ERR NOT_FOUND";
    }
    if (record.status !== Status.ACTIVE) {
      return "ERR BAD_ARG";
    }
    const consumed = record.nights - record.remaining;
    const nextRemaining = nights - consumed;
    if (nextRemaining <= 0 || guests > ROOM_CAPACITY[record.kind]) {
      return "ERR BAD_ARG";
    }
    journal.capture(state);
    record.nights = nights;
    record.remaining = nextRemaining;
    record.guests = guests;
    record.rate = rate;
    return `OK booking=${bookingId} nights=${nights} guests=${guests} rate=${rate}`;
  }

  function cancel(fields) {
    if (!state.initialized) {
      return "ERR EMPTY";
    }
    let bookingId;
    try {
      [bookingId] = requireFields(fields, ["id"]);
      bookingId = decodeId(bookingId);
    } catch (error) {
      return "ERR BAD_ARG";
    }
    const record = createRegistry(state.records).find(bookingId);
    if (record === undefined) {
      return "ERR NOT_FOUND";
    }
    if (record.status !== Status.ACTIVE) {
      return "ERR BAD_ARG";
    }
    const fee = Math.floor(record.rate * record.remaining / 4);
    journal.capture(state);
    record.status = Status.CANCELLED;
    state.cancelled += 1;
    state.cash += fee;
    state.revenue += fee;
    state.rating = clamping(state.rating - 200, 0, 10000);
    return `OK booking=${bookingId} fee=${fee}`;
  }

  function advance(fields) {
    if (!state.initialized) {
      return "ERR EMPTY";
    }
    let days;
    try {
      [days] = requireFields(fields, ["days"]);
      days = decodeInt(days, 1, 30, "days");
    } catch (error) {
      return "ERR BAD_ARG";
    }
    journal.capture(state);
    let earned = 0;
    let finished = 0;
    const serviceLimit = state.staff * 8;
    for (let dayIndex = 0; dayIndex < days; dayIndex += 1) {
      for (const record of state.records) {
        if (record.status !== Status.ACTIVE) {
          continue;
        }
        earned += record.rate;
        state.cash += record.rate;
        state.revenue += record.rate;
        record.remaining -= 1;
        if (record.remaining === 0) {
          record.status = Status.COMPLETED;
          state.completed += 1;
          finished += 1;
        }
      }
      const load = createRegistry(state.records).active()
        .reduce((sum, item) => sum + item.guests, 0);
      if (load > 0 && load <= serviceLimit) {
        state.rating = clamping(state.rating + 20, 0, 10000);
      } else if (load > serviceLimit) {
        const penalty = Math.min(500,
          Math.floor((load - serviceLimit) * 100 / serviceLimit));
        state.rating = clamping(state.rating - penalty, 0, 10000);
      }
      state.day += 1;
    }
    return (`OK day=${state.day} revenue=${earned} completed=${finished} ` +
      `rating=${state.rating}`);
  }

  function rollback(fields) {
    if (!state.initialized) {
      return "ERR EMPTY";
    }
    let steps;
    try {
      [steps] = requireFields(fields, ["steps"]);
      steps = decodeInt(steps, 1, JOURNAL_LIMIT, "steps");
    } catch (error) {
      return "ERR BAD_ARG";
    }
    const restored = journal.rollback(steps);
    if (restored === undefined) {
      return "ERR EMPTY";
    }
    state = restored;
    return (`OK day=${state.day} ` +
      `active=${createRegistry(state.records).active().length} ` +
      `journal=${journal.size()}`);
  }

  function getState() {
    return state;
  }

  return { initialize, book, modify, cancel, advance, rollback, getState };
}

module.exports = { createOperationEngine };
