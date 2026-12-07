"use strict";

const { WEEK_MINUTES } = require("./domain");

function utilizationBp(minutes, windowMinutes) {
  // Integer floor basis points avoid cross-language floating-point ties.
  if (windowMinutes <= 0) {
    return 0;
  }
  return Math.floor((minutes * 10000) / windowMinutes);
}

function rankUtilization(minutes, windowMinutes) {
  return utilizationBp(minutes, windowMinutes);
}

function roomMetrics(registry, roomId) {
  // Return a plain rollup so formatters stay free of repository details.
  const room = registry.getRoom(roomId);
  const count = registry.bookingCount(roomId);
  const minutes = registry.bookedMinutes(roomId, 0, WEEK_MINUTES);
  return { room, count, minutes, utilBp: utilizationBp(minutes, WEEK_MINUTES) };
}

function averageMinutes(registry) {
  // Aggregate mean active booking duration; zero for an empty schedule.
  const durations = registry.roomIds().flatMap((roomId) => {
    return registry.bookingsFor(roomId).map((booking) => booking.duration);
  });
  if (durations.length === 0) {
    return 0;
  }
  const total = durations.reduce((sum, value) => sum + value, 0);
  return Math.floor(total / durations.length);
}

function renderRoom(metrics) {
  const room = metrics.room;
  return `OK ROOM ${room.roomId} capacity=${room.capacity} floor=${room.floor} ` +
    `bookings=${metrics.count} minutes=${metrics.minutes} util_bp=${metrics.utilBp}`;
}

function renderFindRow(room) {
  return `ROOM ${room.roomId} floor=${room.floor} capacity=${room.capacity}`;
}

function renderRank(position, roomId, minutes, utilBp) {
  return `RANK ${position} ${roomId} minutes=${minutes} util_bp=${utilBp}`;
}

function renderError(code) {
  return `ERR ${code}`;
}

module.exports = {
  utilizationBp, rankUtilization, roomMetrics, averageMinutes,
  renderRoom, renderFindRow, renderRank, renderError,
};
