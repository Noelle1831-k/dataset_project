"use strict";

const parser = require("./parser");
const { Room } = require("./store");

function addRoom(store, journal, parts) {
  const parsed = parser.parseRoomArgs(parts);
  if (parsed.err !== null) {
    return parsed.err;
  }
  if (store.full()) {
    return "ERR FULL";
  }
  if (store.has(parsed.room.id)) {
    return "ERR DUP";
  }
  const entity = new Room(parsed.room.id, parsed.room.zone, parsed.room.capacity, parsed.room.area);
  store.insert(entity);
  journal.push("add", entity.snapshot(), 0);
  return "OK ADD " + entity.id;
}

function setOccupancy(store, journal, parts) {
  const parsed = parser.parseOccArgs(parts);
  if (parsed.err !== null) {
    return parsed.err;
  }
  const room = store.get(parsed.id);
  if (room === null) {
    return "ERR NOTFOUND";
  }
  if (parsed.occupants > room.capacity) {
    return "ERR CAP";
  }
  const previous = room.occupancy;
  if (previous !== parsed.occupants) {
    journal.push("occ", room.snapshot(), previous);
    room.occupancy = parsed.occupants;
  }
  return "OK OCC " + parsed.id + " " + parsed.occupants;
}

function deleteRoom(store, journal, parts) {
  const parsed = parser.parseIdArgs(parts, 2);
  if (parsed.err !== null) {
    return parsed.err;
  }
  const room = store.get(parsed.id);
  if (room === null) {
    return "ERR NOTFOUND";
  }
  journal.push("del", room.snapshot(), room.occupancy);
  store.drop(parsed.id);
  return "OK DEL " + parsed.id;
}

module.exports = { addRoom, setOccupancy, deleteRoom };
