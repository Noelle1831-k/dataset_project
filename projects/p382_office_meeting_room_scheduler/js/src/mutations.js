"use strict";

const { Room, Booking } = require("./store");

function validateInterval(start, end) {
  if (start < 0 || end < 0 || start >= end || end > 1440) {
    return "TIME";
  }
  return null;
}

function priceFor(rate, duration) {
  return Math.floor((rate * duration) / 60);
}

function overlappingBooking(store, roomId, start, end, ignoreId) {
  const ignored = ignoreId === undefined ? -1 : ignoreId;
  for (const booking of store.roomBookings(roomId)) {
    if (booking.bookingId === ignored) {
      continue;
    }
    if (booking.start < end && start < booking.end) {
      return booking;
    }
  }
  return null;
}

function roomCommand(store, roomId, capacity, rate) {
  if (roomId <= 0 || capacity < 1 || capacity > 1000) {
    return { error: "RANGE", action: null, line: null };
  }
  if (rate < 0 || rate > 100000) {
    return { error: "RANGE", action: null, line: null };
  }
  const existing = store.room(roomId);
  let kind = "NEW";
  if (existing !== undefined) {
    for (const booking of store.roomBookings(roomId)) {
      if (booking.attendees > capacity) {
        return { error: "CAPACITY", action: null, line: null };
      }
    }
    existing.capacity = capacity;
    existing.rate = rate;
    kind = "UPDATE";
  } else {
    store.putRoom(new Room(roomId, capacity, rate));
  }
  const line = "OK ROOM " + roomId + " " + capacity + " " + rate + " " + kind;
  return { error: null, action: "ROOM", line };
}

function bookCommand(store, bookingId, roomId, start, end, attendees) {
  if (bookingId <= 0 || attendees <= 0) {
    return { error: "RANGE", action: null, line: null };
  }
  if (store.booking(bookingId) !== undefined) {
    return { error: "DUP_BOOKING", action: null, line: null };
  }
  const room = store.room(roomId);
  if (room === undefined) {
    return { error: "ROOM_NOT_FOUND", action: null, line: null };
  }
  const timeError = validateInterval(start, end);
  if (timeError !== null) {
    return { error: timeError, action: null, line: null };
  }
  if (attendees > room.capacity) {
    return { error: "CAPACITY", action: null, line: null };
  }
  if (overlappingBooking(store, roomId, start, end) !== null) {
    return { error: "OVERLAP", action: null, line: null };
  }
  const value = priceFor(room.rate, end - start);
  store.putBooking(new Booking(bookingId, roomId, start, end, attendees, value));
  const line =
    "OK BOOK " + bookingId + " " + roomId + " " + start + " " + end + " " + value;
  return { error: null, action: "BOOK", line };
}

function cancelCommand(store, bookingId) {
  if (bookingId <= 0) {
    return { error: "RANGE", action: null, line: null };
  }
  if (store.booking(bookingId) === undefined) {
    return { error: "BOOKING_NOT_FOUND", action: null, line: null };
  }
  store.removeBooking(bookingId);
  return {
    error: null,
    action: "CANCEL",
    line: "OK CANCEL " + bookingId,
  };
}

function moveCommand(store, bookingId, roomId, start, end) {
  if (bookingId <= 0) {
    return { error: "RANGE", action: null, line: null };
  }
  const booking = store.booking(bookingId);
  if (booking === undefined) {
    return { error: "BOOKING_NOT_FOUND", action: null, line: null };
  }
  const room = store.room(roomId);
  if (room === undefined) {
    return { error: "ROOM_NOT_FOUND", action: null, line: null };
  }
  const timeError = validateInterval(start, end);
  if (timeError !== null) {
    return { error: timeError, action: null, line: null };
  }
  if (booking.attendees > room.capacity) {
    return { error: "CAPACITY", action: null, line: null };
  }
  if (overlappingBooking(store, roomId, start, end, bookingId) !== null) {
    return { error: "OVERLAP", action: null, line: null };
  }
  const value = priceFor(room.rate, end - start);
  booking.roomId = roomId;
  booking.start = start;
  booking.end = end;
  booking.price = value;
  const line =
    "OK MOVE " + bookingId + " " + roomId + " " + start + " " + end + " " + value;
  return { error: null, action: "MOVE", line };
}

module.exports = {
  validateInterval,
  priceFor,
  overlappingBooking,
  roomCommand,
  bookCommand,
  cancelCommand,
  moveCommand,
};
