"use strict";

const parser = require("./parser");

function aggregate(rooms) {
  let occupancy = 0;
  let capacity = 0;
  for (let i = 0; i < rooms.length; i += 1) {
    occupancy += rooms[i].occupancy;
    capacity += rooms[i].capacity;
  }
  if (capacity <= 0) {
    return { occupancy, capacity, bps: 0 };
  }
  return { occupancy, capacity, bps: Math.floor((occupancy * 10000) / capacity) };
}

function zoneRooms(store, zone) {
  if (!parser.validName(zone)) {
    return null;
  }
  const picked = [];
  const rooms = store.rooms();
  for (let i = 0; i < rooms.length; i += 1) {
    if (rooms[i].zone === zone) {
      picked.push(rooms[i]);
    }
  }
  if (picked.length === 0) {
    return null;
  }
  return picked;
}

function scopeLine(store, parts) {
  let rooms = store.rooms();
  let scope = "ALL";
  if (parts.length === 2) {
    scope = parts[1];
    rooms = zoneRooms(store, scope);
    if (rooms === null) {
      return "ERR NOTFOUND";
    }
  } else if (parts.length !== 1) {
    return "ERR ARG";
  }
  const agg = aggregate(rooms);
  return "UTIL " + scope + " " + agg.occupancy + " " + agg.capacity + " " + agg.bps;
}

function compareHits(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.room.id < b.room.id) {
    return -1;
  }
  if (a.room.id > b.room.id) {
    return 1;
  }
  return 0;
}

function overRooms(store, parts) {
  if (parts.length !== 2) {
    return "ERR ARG";
  }
  const limit = parser.parsePositiveInt(parts[1], 0, 10000);
  if (limit === null) {
    return "ERR RANGE";
  }
  const hits = [];
  const rooms = store.rooms();
  for (let i = 0; i < rooms.length; i += 1) {
    const score = rooms[i].bps();
    if (score >= limit) {
      hits.push({ room: rooms[i], score });
    }
  }
  hits.sort(compareHits);
  const lines = ["OVER " + hits.length];
  for (let i = 0; i < hits.length; i += 1) {
    lines.push(hits[i].room.id + " " + hits[i].score);
  }
  return lines.join("\n");
}

function zoneLine(store, parts) {
  if (parts.length !== 2) {
    return "ERR ARG";
  }
  const zone = parts[1];
  const rooms = zoneRooms(store, zone);
  if (rooms === null) {
    return "ERR NOTFOUND";
  }
  const lines = ["ZONE " + zone + " " + rooms.length];
  for (let i = 0; i < rooms.length; i += 1) {
    lines.push(rooms[i].id + " " + rooms[i].capacity + " " + rooms[i].occupancy);
  }
  return lines.join("\n");
}

module.exports = { aggregate, zoneRooms, scopeLine, overRooms, zoneLine };
