"use strict";

// Indexed booking repository built around a live records array.
const { Status } = require("./domain");

function createRegistry(records) {
  function find(bookingId) {
    for (let index = 0; index < records.length; index += 1) {
      if (records[index].bookingId === bookingId) {
        return records[index];
      }
    }
    return undefined;
  }

  function contains(bookingId) {
    return find(bookingId) !== undefined;
  }

  function append(booking) {
    records.push(booking);
    return booking;
  }

  function active() {
    return records.filter((item) => item.status === Status.ACTIVE);
  }

  function usedRooms(kind) {
    let used = 0;
    for (const item of active()) {
      if (item.kind === kind) {
        used += 1;
      }
    }
    return used;
  }

  function statusCount(status) {
    return records.filter((item) => item.status === status).length;
  }

  return { find, contains, append, active, usedRooms, statusCount };
}

module.exports = { createRegistry };
