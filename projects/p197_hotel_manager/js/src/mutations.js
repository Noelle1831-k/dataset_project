"use strict";

const { parseClass, parseName, parseIntRange } = require("./parser");
const {
  makeRoom,
  makeBooking,
  ROOM_FREE,
  ROOM_OCC,
  BOOK_PENDING,
  BOOK_OPEN,
  BOOK_CLOSED,
} = require("./store");

const MAX_ROOMS = 40;
const MAX_BOOKINGS = 200;
const MAX_STAFF = 20;

function ok(detail) {
  return "OK " + detail;
}

function doInit(hotel, history, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const rooms = parseIntRange(tokens[1], 0, MAX_ROOMS);
  const capital = parseIntRange(tokens[2], 0, 1000000);
  if (rooms === null || capital === null) {
    return "ERR ARG";
  }
  hotel.reset(rooms, capital);
  history.clear();
  return ok("init rooms=" + String(rooms) + " capital=" + String(capital));
}

function doAddroom(hotel, history, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const klass = parseClass(tokens[1]);
  const base = parseIntRange(tokens[2], 10, 500);
  if (klass === null) {
    return "ERR CLASS";
  }
  if (base === null) {
    return "ERR ARG";
  }
  if (hotel.rooms.length >= MAX_ROOMS) {
    return "ERR LIMIT";
  }
  if (hotel.capital < 50) {
    return "ERR FUNDS";
  }
  const rid = "R" + String(hotel.rooms.length + 1);
  history.record(hotel, "ADDROOM " + rid);
  hotel.capital -= 50;
  hotel.rooms.push(makeRoom(rid, klass, base));
  return ok("room " + rid + " " + klass + " " + String(base));
}

function doBook(hotel, history, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const rid = tokens[1];
  const nights = parseIntRange(tokens[2], 1, 30);
  const guest = parseName(tokens[3]);
  if (nights === null || guest === null) {
    return "ERR ARG";
  }
  const room = hotel.findRoom(rid);
  if (room === null) {
    return "ERR ROOM";
  }
  if (room.booking !== null || room.state === ROOM_OCC) {
    return "ERR BUSY";
  }
  if (hotel.bookings.length >= MAX_BOOKINGS) {
    return "ERR LIMIT";
  }
  const bid = "B" + String(hotel.nextBooking);
  const price = hotel.nightlyPrice(room);
  history.record(hotel, "BOOK " + bid);
  hotel.nextBooking += 1;
  room.booking = bid;
  hotel.bookings.push(makeBooking(bid, rid, nights, guest, price));
  return ok("booking " + bid + " room " + rid + " price " + String(price));
}

function doCheckin(hotel, history, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  const booking = hotel.findBooking(tokens[1]);
  if (booking === null) {
    return "ERR BOOKING";
  }
  if (booking.state !== BOOK_PENDING) {
    return "ERR STATE";
  }
  const room = hotel.findRoom(booking.room);
  if (room === null) {
    return "ERR ROOM";
  }
  history.record(hotel, "CHECKIN " + booking.id);
  booking.state = BOOK_OPEN;
  room.state = ROOM_OCC;
  hotel.guests += 1;
  return ok("checkin " + booking.id + " room " + booking.room);
}

function doCheckout(hotel, history, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const booking = hotel.findBooking(tokens[1]);
  const rating = parseIntRange(tokens[2], 1, 5);
  if (booking === null) {
    return "ERR BOOKING";
  }
  if (rating === null) {
    return "ERR RATING";
  }
  if (booking.state !== BOOK_OPEN) {
    return "ERR STATE";
  }
  const room = hotel.findRoom(booking.room);
  const amount = booking.nights * booking.price;
  history.record(hotel, "CHECKOUT " + booking.id);
  booking.state = BOOK_CLOSED;
  booking.rating = rating;
  hotel.revenue += amount;
  if (room !== null) {
    room.state = ROOM_FREE;
    room.booking = null;
  }
  return ok("checkout " + booking.id + " amount " + String(amount));
}

function doPrice(hotel, history, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const room = hotel.findRoom(tokens[1]);
  const base = parseIntRange(tokens[2], 10, 500);
  if (room === null) {
    return "ERR ROOM";
  }
  if (base === null) {
    return "ERR ARG";
  }
  history.record(hotel, "PRICE " + room.id);
  room.base = base;
  return ok("price " + room.id + " " + String(base));
}

function doStaff(hotel, history, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const name = parseName(tokens[1]);
  const wage = parseIntRange(tokens[2], 10, 400);
  if (name === null || wage === null) {
    return "ERR ARG";
  }
  if (hotel.findStaff(name) !== null) {
    return "ERR DUP";
  }
  if (hotel.staff.length >= MAX_STAFF) {
    return "ERR LIMIT";
  }
  history.record(hotel, "STAFF " + name);
  hotel.staff.push({ name: name, wage: wage });
  hotel.capital -= wage;
  return ok("staff " + name + " " + String(wage));
}

module.exports = {
  MAX_ROOMS,
  MAX_BOOKINGS,
  MAX_STAFF,
  doInit,
  doAddroom,
  doBook,
  doCheckin,
  doCheckout,
  doPrice,
  doStaff,
};
