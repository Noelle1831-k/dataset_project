"use strict";

const { ROOM_OCC, BOOK_CLOSED } = require("./store");
const { openBookingCount, pendingBookingCount, closedBookingCount } = require("./query");

function totalWages(hotel) {
  let total = 0;
  for (let i = 0; i < hotel.staff.length; i += 1) {
    total += hotel.staff[i].wage;
  }
  return total;
}

function averageRatingX100(hotel) {
  let total = 0;
  let count = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    const booking = hotel.bookings[i];
    if (booking.state !== BOOK_CLOSED) {
      continue;
    }
    if (booking.rating <= 0) {
      continue;
    }
    total += booking.rating;
    count += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor((total * 100) / count);
}

function medianRatingX100(hotel) {
  const values = [];
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    const booking = hotel.bookings[i];
    if (booking.state !== BOOK_CLOSED) {
      continue;
    }
    if (booking.rating <= 0) {
      continue;
    }
    values.push(booking.rating);
  }
  if (values.length === 0) {
    return 0;
  }
  values.sort(function (a, b) {
    return a - b;
  });
  const n = values.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[mid] * 100;
  }
  return Math.floor((values[mid - 1] + values[mid]) * 100 / 2);
}

function occupancyPct(hotel) {
  if (hotel.rooms.length === 0) {
    return 0;
  }
  return Math.floor((hotel.occupiedCount() * 100) / hotel.rooms.length);
}

function totalNights(hotel) {
  let total = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    if (hotel.bookings[i].state === BOOK_CLOSED) {
      total += hotel.bookings[i].nights;
    }
  }
  return total;
}

function doStats(hotel) {
  const line =
    "STATS rooms=" + String(hotel.rooms.length) +
    " occupied=" + String(hotel.occupiedCount()) +
    " revenue=" + String(hotel.revenue) +
    " bookings=" + String(hotel.bookings.length) +
    " pending=" + String(pendingBookingCount(hotel)) +
    " open=" + String(openBookingCount(hotel)) +
    " closed=" + String(closedBookingCount(hotel)) +
    " rating=" + String(averageRatingX100(hotel)) +
    " median=" + String(medianRatingX100(hotel)) +
    " occ=" + String(occupancyPct(hotel)) +
    " nights=" + String(totalNights(hotel)) +
    " staff=" + String(hotel.staff.length) +
    " wages=" + String(totalWages(hotel));
  return [line];
}

function freeRoomCount(hotel) {
  let total = 0;
  for (let i = 0; i < hotel.rooms.length; i += 1) {
    if (hotel.rooms[i].state !== ROOM_OCC) {
      total += 1;
    }
  }
  return total;
}

function doState(hotel, history) {
  const line =
    "STATE rooms=" + String(hotel.rooms.length) +
    " free=" + String(freeRoomCount(hotel)) +
    " pending=" + String(pendingBookingCount(hotel)) +
    " open=" + String(openBookingCount(hotel)) +
    " revenue=" + String(hotel.revenue) +
    " capital=" + String(hotel.capital) +
    " staff=" + String(hotel.staff.length) +
    " undo=" + String(history.depth()) +
    " last=" + String(history.lastLabel());
  return [line];
}

module.exports = {
  totalWages,
  averageRatingX100,
  medianRatingX100,
  occupancyPct,
  totalNights,
  doStats,
  freeRoomCount,
  doState,
};
