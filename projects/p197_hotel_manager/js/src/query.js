"use strict";

const { ROOM_OCC, BOOK_CLOSED, BOOK_OPEN, BOOK_PENDING } = require("./store");

const ROOM_STATE_TEXT = { FREE: "free", OCC: "occupied" };
const BOOK_STATE_TEXT = { PEND: "pending", OPEN: "open", CLOSED: "closed" };

function roomLine(room) {
  const state = ROOM_STATE_TEXT[room.state] || "free";
  return "ROOM " + room.id + " " + room.class + " " + String(room.base) + " " + state;
}

function bookingLine(booking) {
  const state = BOOK_STATE_TEXT[booking.state] || "pending";
  return (
    "BOOKING " +
    booking.id +
    " " +
    booking.room +
    " " +
    String(booking.nights) +
    " " +
    booking.guest +
    " " +
    state +
    " " +
    String(booking.rating)
  );
}

function staffLine(member) {
  return "STAFF " + member.name + " " + String(member.wage);
}

function listRooms(hotel) {
  const lines = ["ROOMS " + String(hotel.rooms.length)];
  for (let i = 0; i < hotel.rooms.length; i += 1) {
    lines.push(roomLine(hotel.rooms[i]));
  }
  return lines;
}

function listBookings(hotel) {
  const lines = ["BOOKINGS " + String(hotel.bookings.length)];
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    lines.push(bookingLine(hotel.bookings[i]));
  }
  return lines;
}

function listStaff(hotel) {
  const lines = ["STAFFS " + String(hotel.staff.length)];
  for (let i = 0; i < hotel.staff.length; i += 1) {
    lines.push(staffLine(hotel.staff[i]));
  }
  return lines;
}

function filterRooms(hotel, state) {
  const picked = [];
  for (let i = 0; i < hotel.rooms.length; i += 1) {
    if (hotel.rooms[i].state === state) {
      picked.push(hotel.rooms[i]);
    }
  }
  return picked;
}

function activeBookings(hotel) {
  const busy = [];
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    if (hotel.bookings[i].state === BOOK_OPEN) {
      busy.push(hotel.bookings[i]);
    }
  }
  if (busy.length === 0) {
    return busy;
  }
  const order = [];
  for (let i = 0; i < busy.length; i += 1) {
    order.push(busy[i].id);
  }
  order.sort();
  const sorted = [];
  for (let i = 0; i < order.length; i += 1) {
    for (let j = 0; j < busy.length; j += 1) {
      if (busy[j].id === order[i]) {
        sorted.push(busy[j]);
        break;
      }
    }
  }
  return sorted;
}

function openBookingCount(hotel) {
  let total = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    if (hotel.bookings[i].state === BOOK_OPEN) {
      total += 1;
    }
  }
  return total;
}

function pendingBookingCount(hotel) {
  let total = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    if (hotel.bookings[i].state === BOOK_PENDING) {
      total += 1;
    }
  }
  return total;
}

function occupiedRooms(hotel) {
  return filterRooms(hotel, ROOM_OCC);
}

function closedBookingCount(hotel) {
  let total = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    if (hotel.bookings[i].state === BOOK_CLOSED) {
      total += 1;
    }
  }
  return total;
}

function doQuery(hotel, tokens) {
  if (tokens.length === 2 && tokens[1] === "rooms") {
    return listRooms(hotel);
  }
  if (tokens.length === 2 && tokens[1] === "bookings") {
    return listBookings(hotel);
  }
  if (tokens.length === 2 && tokens[1] === "staff") {
    return listStaff(hotel);
  }
  if (tokens.length === 2 && tokens[1] === "occupied") {
    const taken = occupiedRooms(hotel);
    const lines = ["OCCUPIED " + String(taken.length)];
    for (let i = 0; i < taken.length; i += 1) {
      lines.push(roomLine(taken[i]));
    }
    return lines;
  }
  if (tokens.length === 2 && tokens[1] === "active") {
    const busy = activeBookings(hotel);
    const lines = ["ACTIVE " + String(busy.length)];
    for (let i = 0; i < busy.length; i += 1) {
      lines.push(bookingLine(busy[i]));
    }
    return lines;
  }
  if (tokens.length === 3 && tokens[1] === "room") {
    const room = hotel.findRoom(tokens[2]);
    if (room === null) {
      return ["ERR ROOM"];
    }
    return [roomLine(room)];
  }
  if (tokens.length === 3 && tokens[1] === "booking") {
    const booking = hotel.findBooking(tokens[2]);
    if (booking === null) {
      return ["ERR BOOKING"];
    }
    return [bookingLine(booking)];
  }
  if (tokens.length === 3 && tokens[1] === "staff") {
    const member = hotel.findStaff(tokens[2]);
    if (member === null) {
      return ["ERR STAFF"];
    }
    return [staffLine(member)];
  }
  return ["ERR ARG"];
}

module.exports = {
  ROOM_STATE_TEXT,
  BOOK_STATE_TEXT,
  roomLine,
  bookingLine,
  staffLine,
  listRooms,
  listBookings,
  listStaff,
  filterRooms,
  activeBookings,
  openBookingCount,
  pendingBookingCount,
  occupiedRooms,
  closedBookingCount,
  doQuery,
};
