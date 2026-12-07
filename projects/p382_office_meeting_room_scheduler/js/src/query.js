"use strict";

function intersects(booking, start, end) {
  return booking.start < end && start < booking.end;
}

function queryBookings(store, roomId, start, end) {
  const selected = [];
  for (const booking of store.roomBookings(roomId)) {
    if (intersects(booking, start, end)) {
      selected.push(booking);
    }
  }
  selected.sort((left, right) => {
    const byStart = left.start - right.start;
    if (byStart !== 0) {
      return byStart;
    }
    return left.bookingId - right.bookingId;
  });
  return selected;
}

function roomUsage(store, roomId) {
  let minutes = 0;
  let revenue = 0;
  let count = 0;
  for (const booking of store.roomBookings(roomId)) {
    minutes += booking.end - booking.start;
    revenue += booking.price;
    count += 1;
  }
  return { minutes, revenue, bookings: count };
}

function formatQuery(bookings) {
  const lines = ["OK QUERY " + bookings.length];
  for (const booking of bookings) {
    lines.push(
      "B " +
        booking.bookingId +
        " " +
        booking.start +
        " " +
        booking.end +
        " " +
        booking.attendees +
        " " +
        booking.price
    );
  }
  return lines;
}

function allRoomUsages(store) {
  const rows = [];
  for (const roomId of store.rooms.keys()) {
    rows.push([roomId, roomUsage(store, roomId)]);
  }
  return rows;
}

module.exports = {
  intersects,
  queryBookings,
  roomUsage,
  formatQuery,
  allRoomUsages,
};
