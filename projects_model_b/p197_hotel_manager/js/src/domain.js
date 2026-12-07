"use strict";

// Domain entities, room policy, and deep-copy state helpers.
const Status = Object.freeze({ ACTIVE: 1, COMPLETED: 2, CANCELLED: 3 });
const ROOM_TYPES = Object.freeze(["standard", "deluxe", "suite"]);
const ROOM_CAPACITY = Object.freeze({ standard: 2, deluxe: 3, suite: 4 });
const JOURNAL_LIMIT = 64;
const INITIAL_RATING = 7000;

function createBooking(bookingId, kind, nights, guests, rate) {
  return {
    bookingId,
    kind,
    nights,
    remaining: nights,
    guests,
    rate,
    status: Status.ACTIVE,
  };
}

function cloneBooking(booking) {
  return {
    bookingId: booking.bookingId,
    kind: booking.kind,
    nights: booking.nights,
    remaining: booking.remaining,
    guests: booking.guests,
    rate: booking.rate,
    status: booking.status,
  };
}

function createState(initialized = false, cash = 0, rooms = 0, staff = 0) {
  return {
    initialized,
    cash,
    rooms,
    staff,
    day: 0,
    rating: INITIAL_RATING,
    revenue: 0,
    completed: 0,
    cancelled: 0,
    records: [],
  };
}

function cloneState(state) {
  return {
    initialized: state.initialized,
    cash: state.cash,
    rooms: state.rooms,
    staff: state.staff,
    day: state.day,
    rating: state.rating,
    revenue: state.revenue,
    completed: state.completed,
    cancelled: state.cancelled,
    records: state.records.map(cloneBooking),
  };
}

function inventory(rooms) {
  const standard = Math.floor(rooms / 2);
  const deluxe = Math.floor(rooms / 3);
  return { standard, deluxe, suite: rooms - standard - deluxe };
}

function buildBooking(bookingId, kind, nights, guests, rate) {
  if (!ROOM_TYPES.includes(kind)) {
    throw new Error("unknown room kind");
  }
  if (guests < 1 || guests > ROOM_CAPACITY[kind]) {
    throw new Error("guest capacity violation");
  }
  if (nights < 1 || nights > 30) {
    throw new Error("night range violation");
  }
  if (rate < 1 || rate > 1000000) {
    throw new Error("rate range violation");
  }
  return createBooking(bookingId, kind, nights, guests, rate);
}

module.exports = {
  Status,
  ROOM_TYPES,
  ROOM_CAPACITY,
  JOURNAL_LIMIT,
  INITIAL_RATING,
  createState,
  cloneState,
  inventory,
  buildBooking,
};
