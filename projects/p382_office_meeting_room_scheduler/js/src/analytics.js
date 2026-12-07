"use strict";

const { rankedRooms } = require("./ranking");

function medianDuration(durations) {
  if (durations.length === 0) {
    return 0;
  }
  const ordered = durations.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function collectStats(store) {
  const rooms = store.roomCount();
  const bookings = store.bookingCount();
  let minutes = 0;
  let revenue = 0;
  const durations = [];
  for (const booking of store.activeBookings()) {
    const duration = booking.end - booking.start;
    durations.push(duration);
    minutes += duration;
    revenue += booking.price;
  }
  let average = 0;
  if (bookings > 0) {
    average = Math.floor(minutes / bookings);
  }
  const median = medianDuration(durations);
  let utilization = 0;
  if (rooms > 0) {
    utilization = Math.floor((minutes * 10000) / (rooms * 1440));
  }
  const best = rankedRooms(store, 1);
  const busiest = best.length > 0 ? best[0].roomId : -1;
  return { rooms, bookings, minutes, revenue, average, median, busiest, utilization };
}

function formatStats(stats) {
  return (
    "OK STATS " +
    stats.rooms +
    " " +
    stats.bookings +
    " " +
    stats.minutes +
    " " +
    stats.revenue +
    " " +
    stats.average +
    " " +
    stats.median +
    " " +
    stats.busiest +
    " " +
    stats.utilization
  );
}

module.exports = { medianDuration, collectStats, formatStats };
