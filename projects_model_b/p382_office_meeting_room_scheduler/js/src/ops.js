"use strict";

const {
  DomainError, ensureHost, ensureRoomFields, ensureWindow, createRoom, createBooking,
} = require("./domain");
const { decodeId, decodeInt, requireKeys } = require("./lexer");

function createOps(registry, journal) {
  // Mutations validate fully before taking a snapshot or touching state.
  function addRoom(parsed) {
    requireKeys(parsed, ["room", "capacity", "floor"]);
    const roomId = decodeId(parsed.args.room, 12);
    const capacity = decodeInt(parsed.args.capacity);
    const floor = decodeInt(parsed.args.floor);
    ensureRoomFields(capacity, floor);
    const room = createRoom(roomId, capacity, floor);
    const pending = registry.snapshot();
    registry.addRoom(room);
    journal.record(pending);
    return [`OK ROOM ${roomId} capacity=${capacity} floor=${floor}`];
  }

  function book(parsed) {
    requireKeys(parsed, ["room", "start", "duration", "host"]);
    const roomId = decodeId(parsed.args.room, 12);
    const start = decodeInt(parsed.args.start);
    const duration = decodeInt(parsed.args.duration);
    const host = ensureHost(decodeId(parsed.args.host, 16));
    ensureWindow(start, duration);
    registry.getRoom(roomId);
    if (!registry.isAvailable(roomId, start, duration)) {
      throw new DomainError("CONFLICT");
    }
    const bookingId = registry.nextBookingId();
    const booking = createBooking(bookingId, roomId, start, duration, host);
    const pending = registry.snapshot();
    registry.addBooking(booking);
    journal.record(pending);
    return [`OK BOOK ${bookingId} room=${roomId} start=${start} end=${booking.end} host=${host}`];
  }

  function cancel(parsed) {
    requireKeys(parsed, ["booking"]);
    const bookingId = decodeId(parsed.args.booking, 12);
    const booking = registry.getBooking(bookingId);
    const pending = registry.snapshot();
    registry.removeBooking(bookingId);
    journal.record(pending);
    return [`OK CANCEL ${bookingId} room=${booking.roomId}`];
  }

  function rollback(parsed) {
    requireKeys(parsed, ["steps"]);
    const steps = decodeInt(parsed.args.steps);
    const applied = journal.rollback(steps, registry);
    return [`OK ROLLBACK steps=${steps} applied=${applied}`];
  }

  return { addRoom, book, cancel, rollback };
}

module.exports = { createOps };
