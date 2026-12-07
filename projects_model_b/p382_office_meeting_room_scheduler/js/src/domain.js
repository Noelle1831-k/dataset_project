"use strict";

const WEEK_MINUTES = 10080;
const MIN_DURATION = 15;
const MAX_DURATION = 480;
const MIN_CAPACITY = 1;
const MAX_CAPACITY = 50;
const MIN_FLOOR = 0;
const MAX_FLOOR = 50;
const MAX_ROOMS = 64;
const MAX_BOOKINGS = 512;
const MAX_HISTORY = 64;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function ensureRoomFields(capacity, floor) {
  // Inventory invariants are shared by direct creates and future updates.
  if (capacity < MIN_CAPACITY || capacity > MAX_CAPACITY) {
    throw new DomainError("RANGE");
  }
  if (floor < MIN_FLOOR || floor > MAX_FLOOR) {
    throw new DomainError("RANGE");
  }
  return { capacity, floor };
}

function ensureWindow(start, duration, seats = undefined) {
  // Validate a half-open reservation interval inside the scheduling week.
  if (start < 0 || duration < MIN_DURATION || duration > MAX_DURATION) {
    throw new DomainError("RANGE");
  }
  if (start + duration > WEEK_MINUTES) {
    throw new DomainError("RANGE");
  }
  if (seats !== undefined && (seats < MIN_CAPACITY || seats > MAX_CAPACITY)) {
    throw new DomainError("RANGE");
  }
  return { start, duration };
}

function ensureHost(host) {
  // Host labels remain short, printable, and free of whitespace.
  if (!host || host.length > 16 || !/^[A-Za-z0-9_-]+$/.test(host)) {
    throw new DomainError("ARG");
  }
  return host;
}

function createRoom(roomId, capacity, floor) {
  ensureRoomFields(capacity, floor);
  return { roomId, capacity, floor };
}

function createBooking(bookingId, roomId, start, duration, host) {
  ensureWindow(start, duration);
  ensureHost(host);
  return { bookingId, roomId, start, duration, host, end: start + duration };
}

function overlaps(leftStart, leftDuration, rightStart, rightDuration) {
  // Half-open intersection: touching endpoints are legal.
  return leftStart < rightStart + rightDuration && rightStart < leftStart + leftDuration;
}

module.exports = {
  WEEK_MINUTES, MIN_DURATION, MAX_DURATION, MIN_CAPACITY, MAX_CAPACITY,
  MIN_FLOOR, MAX_FLOOR, MAX_ROOMS, MAX_BOOKINGS, MAX_HISTORY,
  DomainError, ensureRoomFields, ensureWindow, ensureHost,
  createRoom, createBooking, overlaps,
};
