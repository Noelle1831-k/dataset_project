"use strict";

const MAX_HISTORY = 400;

function copyRoom(room) {
  return {
    id: room.id,
    class: room.class,
    base: room.base,
    state: room.state,
    booking: room.booking,
  };
}

function copyBooking(booking) {
  return {
    id: booking.id,
    room: booking.room,
    nights: booking.nights,
    guest: booking.guest,
    price: booking.price,
    state: booking.state,
    rating: booking.rating,
  };
}

function copyStaff(member) {
  return { name: member.name, wage: member.wage };
}

function snapshotHotel(hotel) {
  const rooms = [];
  for (let i = 0; i < hotel.rooms.length; i += 1) {
    rooms.push(copyRoom(hotel.rooms[i]));
  }
  const bookings = [];
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    bookings.push(copyBooking(hotel.bookings[i]));
  }
  const staff = [];
  for (let i = 0; i < hotel.staff.length; i += 1) {
    staff.push(copyStaff(hotel.staff[i]));
  }
  return {
    capital: hotel.capital,
    revenue: hotel.revenue,
    guests: hotel.guests,
    nextBooking: hotel.nextBooking,
    rooms: rooms,
    bookings: bookings,
    staff: staff,
  };
}

function restoreHotel(hotel, snap) {
  hotel.capital = snap.capital;
  hotel.revenue = snap.revenue;
  hotel.guests = snap.guests;
  hotel.nextBooking = snap.nextBooking;
  hotel.rooms = [];
  for (let i = 0; i < snap.rooms.length; i += 1) {
    hotel.rooms.push(copyRoom(snap.rooms[i]));
  }
  hotel.bookings = [];
  for (let i = 0; i < snap.bookings.length; i += 1) {
    hotel.bookings.push(copyBooking(snap.bookings[i]));
  }
  hotel.staff = [];
  for (let i = 0; i < snap.staff.length; i += 1) {
    hotel.staff.push(copyStaff(snap.staff[i]));
  }
}

class History {
  constructor() {
    this.frames = [];
    this.dropped = 0;
  }

  clear() {
    this.frames = [];
    this.dropped = 0;
  }

  depth() {
    return this.frames.length;
  }

  lastLabel() {
    if (this.frames.length === 0) {
      return "-";
    }
    return this.frames[this.frames.length - 1].label;
  }

  record(hotel, label) {
    if (this.frames.length >= MAX_HISTORY) {
      this.frames.shift();
      this.dropped += 1;
    }
    this.frames.push({ label: label, snap: snapshotHotel(hotel) });
  }

  undo(hotel) {
    if (this.frames.length === 0) {
      return null;
    }
    const frame = this.frames.pop();
    const label = frame.label;
    restoreHotel(hotel, frame.snap);
    return label;
  }

  peek(index) {
    if (index < 0 || index >= this.frames.length) {
      return null;
    }
    return this.frames[index].label;
  }

  labels() {
    const names = [];
    for (let i = 0; i < this.frames.length; i += 1) {
      names.push(this.frames[i].label);
    }
    return names;
  }
}

module.exports = {
  MAX_HISTORY,
  snapshotHotel,
  restoreHotel,
  History,
};
