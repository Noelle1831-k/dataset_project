"use strict";

const { parseUint } = require("./parser");

const RANK_KEYS = ["revenue", "nights", "rating"];

function roomRevenue(hotel, room) {
  let total = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    const booking = hotel.bookings[i];
    if (booking.room !== room.id) {
      continue;
    }
    if (booking.state !== "CLOSED") {
      continue;
    }
    total += booking.nights * booking.price;
  }
  return total;
}

function roomNights(hotel, room) {
  let total = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    const booking = hotel.bookings[i];
    if (booking.room !== room.id) {
      continue;
    }
    if (booking.state !== "CLOSED") {
      continue;
    }
    total += booking.nights;
  }
  return total;
}

function roomRating(hotel, room) {
  let total = 0;
  let count = 0;
  for (let i = 0; i < hotel.bookings.length; i += 1) {
    const booking = hotel.bookings[i];
    if (booking.room !== room.id) {
      continue;
    }
    if (booking.state !== "CLOSED") {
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

function scoreFor(hotel, room, key) {
  if (key === "revenue") {
    return roomRevenue(hotel, room);
  }
  if (key === "nights") {
    return roomNights(hotel, room);
  }
  return roomRating(hotel, room);
}

function roomNumber(rid) {
  let digits = "";
  for (let i = 0; i < rid.length; i += 1) {
    const ch = rid.charAt(i);
    if (ch >= "0" && ch <= "9") {
      digits += ch;
    }
  }
  if (digits === "") {
    return 0;
  }
  return Number(digits);
}

function buildRows(hotel, key) {
  const rows = [];
  for (let i = 0; i < hotel.rooms.length; i += 1) {
    const room = hotel.rooms[i];
    rows.push({
      id: room.id,
      num: roomNumber(room.id),
      score: scoreFor(hotel, room, key),
    });
  }
  return rows;
}

function sortRows(rows) {
  let pos = 0;
  while (pos < rows.length) {
    let scan = pos + 1;
    while (scan < rows.length) {
      const left = rows[pos];
      const right = rows[scan];
      let swap = false;
      if (right.score > left.score) {
        swap = true;
      } else if (right.score === left.score) {
        if (right.num < left.num) {
          swap = true;
        } else if (right.num === left.num && right.id < left.id) {
          swap = true;
        }
      }
      if (swap) {
        rows[pos] = right;
        rows[scan] = left;
      }
      scan += 1;
    }
    pos += 1;
  }
  return rows;
}

function doRank(hotel, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const key = tokens[1];
  if (RANK_KEYS.indexOf(key) < 0) {
    return ["ERR ARG"];
  }
  const k = parseUint(tokens[2]);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k < 1 || k > 40) {
    return ["ERR ARG"];
  }
  const rows = sortRows(buildRows(hotel, key));
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = [];
  let pos = 0;
  while (pos < limit) {
    const row = rows[pos];
    lines.push("RANK " + String(pos + 1) + " " + key + " " + row.id + " " + String(row.score));
    pos += 1;
  }
  return lines;
}

module.exports = {
  RANK_KEYS,
  roomRevenue,
  roomNights,
  roomRating,
  scoreFor,
  roomNumber,
  buildRows,
  sortRows,
  doRank,
};
