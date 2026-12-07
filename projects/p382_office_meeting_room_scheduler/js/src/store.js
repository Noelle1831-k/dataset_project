"use strict";

class Room {
  constructor(roomId, capacity, rate) {
    this.roomId = roomId;
    this.capacity = capacity;
    this.rate = rate;
  }
}

class Booking {
  constructor(bookingId, roomId, start, end, attendees, price) {
    this.bookingId = bookingId;
    this.roomId = roomId;
    this.start = start;
    this.end = end;
    this.attendees = attendees;
    this.price = price;
  }

  duration() {
    return this.end - this.start;
  }

  overlaps(start, end) {
    return this.start < end && start < this.end;
  }
}

class Store {
  constructor() {
    this.rooms = new Map();
    this.bookings = new Map();
  }

  room(roomId) {
    return this.rooms.get(roomId);
  }

  booking(bookingId) {
    return this.bookings.get(bookingId);
  }

  putRoom(room) {
    this.rooms.set(room.roomId, room);
  }

  putBooking(booking) {
    this.bookings.set(booking.bookingId, booking);
  }

  removeBooking(bookingId) {
    if (this.bookings.has(bookingId)) {
      this.bookings.delete(bookingId);
      return true;
    }
    return false;
  }

  roomBookings(roomId) {
    const result = [];
    for (const booking of this.bookings.values()) {
      if (booking.roomId === roomId) {
        result.push(booking);
      }
    }
    return result;
  }

  activeBookings() {
    return Array.from(this.bookings.values());
  }

  roomCount() {
    return this.rooms.size;
  }

  bookingCount() {
    return this.bookings.size;
  }

  clone() {
    const copy = new Store();
    for (const room of this.rooms.values()) {
      copy.rooms.set(room.roomId, new Room(room.roomId, room.capacity, room.rate));
    }
    for (const booking of this.bookings.values()) {
      copy.bookings.set(
        booking.bookingId,
        new Booking(
          booking.bookingId,
          booking.roomId,
          booking.start,
          booking.end,
          booking.attendees,
          booking.price
        )
      );
    }
    return copy;
  }

  restore(snapshot) {
    this.rooms = new Map();
    this.bookings = new Map();
    for (const room of snapshot.rooms.values()) {
      this.rooms.set(room.roomId, new Room(room.roomId, room.capacity, room.rate));
    }
    for (const booking of snapshot.bookings.values()) {
      this.bookings.set(
        booking.bookingId,
        new Booking(
          booking.bookingId,
          booking.roomId,
          booking.start,
          booking.end,
          booking.attendees,
          booking.price
        )
      );
    }
  }
}

module.exports = { Room, Booking, Store };
