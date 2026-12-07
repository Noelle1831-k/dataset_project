"use strict";

const { DomainError, MAX_ROOMS, MAX_BOOKINGS, WEEK_MINUTES } = require("./domain");

function createRegistry() {
  // Closure state keeps every lookup and counter behind one repository API.
  let rooms = Object.create(null);
  let bookings = Object.create(null);
  let nextBooking = 1;

  const has = (bucket, key) => Object.prototype.hasOwnProperty.call(bucket, key);

  return {
    snapshot() {
      return JSON.parse(JSON.stringify({ rooms, bookings, nextBooking }));
    },
    restore(snapshot) {
      const copy = JSON.parse(JSON.stringify(snapshot));
      rooms = copy.rooms;
      bookings = copy.bookings;
      nextBooking = copy.nextBooking;
    },
    addRoom(room) {
      if (has(rooms, room.roomId)) {
        throw new DomainError("EXISTS");
      }
      if (Object.keys(rooms).length >= MAX_ROOMS) {
        throw new DomainError("LIMIT");
      }
      rooms[room.roomId] = room;
    },
    getRoom(roomId) {
      if (!has(rooms, roomId)) {
        throw new DomainError("NOT_FOUND");
      }
      return rooms[roomId];
    },
    addBooking(booking) {
      if (Object.keys(bookings).length >= MAX_BOOKINGS) {
        throw new DomainError("LIMIT");
      }
      bookings[booking.bookingId] = booking;
      nextBooking += 1;
    },
    getBooking(bookingId) {
      if (!has(bookings, bookingId)) {
        throw new DomainError("NOT_FOUND");
      }
      return bookings[bookingId];
    },
    removeBooking(bookingId) {
      const booking = this.getBooking(bookingId);
      delete bookings[bookingId];
      return booking;
    },
    nextBookingId() {
      return "B" + String(nextBooking);
    },
    roomIds() {
      return Object.keys(rooms).sort();
    },
    bookingsFor(roomId) {
      return Object.values(bookings).filter((booking) => booking.roomId === roomId);
    },
    isAvailable(roomId, start, duration) {
      for (const booking of Object.values(bookings)) {
        if (booking.roomId !== roomId) {
          continue;
        }
        const rightEnd = start + duration;
        if (start < booking.end && booking.start < rightEnd) {
          return false;
        }
      }
      return true;
    },
    bookedMinutes(roomId, fromMin = 0, toMin = WEEK_MINUTES) {
      let total = 0;
      for (const booking of Object.values(bookings)) {
        if (booking.roomId !== roomId) {
          continue;
        }
        const left = Math.max(booking.start, fromMin);
        const right = Math.min(booking.end, toMin);
        if (right > left) {
          total += right - left;
        }
      }
      return total;
    },
    bookingCount(roomId) {
      return Object.values(bookings).filter((booking) => booking.roomId === roomId).length;
    },
  };
}

module.exports = { createRegistry };
