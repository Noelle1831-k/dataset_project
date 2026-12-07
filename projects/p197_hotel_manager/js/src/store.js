"use strict";

const ROOM_FREE = "FREE";
const ROOM_OCC = "OCC";

const BOOK_PENDING = "PEND";
const BOOK_OPEN = "OPEN";
const BOOK_CLOSED = "CLOSED";

const CLASS_MULT = { STD: 100, SUP: 160, DLX: 240 };

function makeRoom(rid, klass, base) {
  return { id: rid, class: klass, base: base, state: ROOM_FREE, booking: null };
}

function makeBooking(bid, rid, nights, guest, price) {
  return {
    id: bid,
    room: rid,
    nights: nights,
    guest: guest,
    price: price,
    state: BOOK_PENDING,
    rating: 0,
  };
}

class Hotel {
  constructor() {
    this.reset(0, 0);
  }

  reset(roomCount, capital) {
    this.capital = capital;
    this.revenue = 0;
    this.guests = 0;
    this.staff = [];
    this.rooms = [];
    this.bookings = [];
    this.nextBooking = 1;
    for (let i = 0; i < roomCount; i += 1) {
      const rid = "R" + String(i + 1);
      this.rooms.push(makeRoom(rid, "STD", 100));
    }
  }

  findRoom(rid) {
    for (let i = 0; i < this.rooms.length; i += 1) {
      if (this.rooms[i].id === rid) {
        return this.rooms[i];
      }
    }
    return null;
  }

  findBooking(bid) {
    for (let i = 0; i < this.bookings.length; i += 1) {
      if (this.bookings[i].id === bid) {
        return this.bookings[i];
      }
    }
    return null;
  }

  findStaff(name) {
    for (let i = 0; i < this.staff.length; i += 1) {
      if (this.staff[i].name === name) {
        return this.staff[i];
      }
    }
    return null;
  }

  roomIndex(rid) {
    let idx = 0;
    while (idx < this.rooms.length) {
      if (this.rooms[idx].id === rid) {
        return idx;
      }
      idx += 1;
    }
    return -1;
  }

  bookingIndex(bid) {
    let idx = 0;
    while (idx < this.bookings.length) {
      if (this.bookings[idx].id === bid) {
        return idx;
      }
      idx += 1;
    }
    return -1;
  }

  occupiedCount() {
    let total = 0;
    for (let i = 0; i < this.rooms.length; i += 1) {
      if (this.rooms[i].state === ROOM_OCC) {
        total += 1;
      }
    }
    return total;
  }

  nightlyPrice(room) {
    const mult = CLASS_MULT[room.class];
    return Math.floor((room.base * mult) / 100);
  }
}

module.exports = {
  ROOM_FREE,
  ROOM_OCC,
  BOOK_PENDING,
  BOOK_OPEN,
  BOOK_CLOSED,
  CLASS_MULT,
  makeRoom,
  makeBooking,
  Hotel,
};
