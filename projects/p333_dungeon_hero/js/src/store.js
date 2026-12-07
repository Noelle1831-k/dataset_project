"use strict";

const parser = require("./parser");

function newState() {
  return { hero: null, rooms: {}, history: [] };
}

function newHero(maxhp, atk, defense, potions) {
  return {
    maxhp: maxhp,
    hp: maxhp,
    atk: atk,
    def: defense,
    gold: 0,
    keys: 0,
    potions: potions,
    alive: 1,
    room: "entrance",
  };
}

function newRoom(rid, depth, ehp, eatk, gold, key, hidden) {
  return {
    id: rid,
    depth: depth,
    ehp: ehp,
    emax: ehp,
    eatk: eatk,
    gold: gold,
    key: key,
    hidden: hidden,
    cleared: ehp === 0 ? 1 : 0,
    links: [],
  };
}

function cloneRoom(room) {
  const copy = Object.assign({}, room);
  copy.links = room.links.slice();
  return copy;
}

function snapshot(state) {
  if (state.hero === null) {
    return { hero: null, rooms: {}, history: [] };
  }
  const rooms = {};
  const ids = Object.keys(state.rooms);
  for (let i = 0; i < ids.length; i += 1) {
    const rid = ids[i];
    rooms[rid] = cloneRoom(state.rooms[rid]);
  }
  return { hero: Object.assign({}, state.hero), rooms: rooms, history: [] };
}

function restore(state, snap) {
  if (snap.hero === null) {
    state.hero = null;
    state.rooms = {};
    return;
  }
  state.hero = Object.assign({}, snap.hero);
  const rooms = {};
  const ids = Object.keys(snap.rooms);
  for (let i = 0; i < ids.length; i += 1) {
    const rid = ids[i];
    rooms[rid] = cloneRoom(snap.rooms[rid]);
  }
  state.rooms = rooms;
}

function roomCount(state) {
  return Object.keys(state.rooms).length;
}

function lookup(state, rid) {
  if (!Object.prototype.hasOwnProperty.call(state.rooms, rid)) {
    return null;
  }
  return state.rooms[rid];
}

function roomExists(state, rid) {
  return Object.prototype.hasOwnProperty.call(state.rooms, rid);
}

function allIds(state) {
  return Object.keys(state.rooms).sort();
}

function canAddRoom(state) {
  return roomCount(state) < parser.MAX_ROOMS;
}

function addRoom(state, room) {
  state.rooms[room.id] = room;
}

function removeRoom(state, rid) {
  if (!roomExists(state, rid)) {
    return false;
  }
  delete state.rooms[rid];
  const ids = Object.keys(state.rooms);
  for (let i = 0; i < ids.length; i += 1) {
    const links = state.rooms[ids[i]].links;
    for (let j = links.length - 1; j >= 0; j -= 1) {
      if (links[j] === rid) {
        links.splice(j, 1);
      }
    }
  }
  return true;
}

function linked(room, rid) {
  for (let i = 0; i < room.links.length; i += 1) {
    if (room.links[i] === rid) {
      return true;
    }
  }
  return false;
}

function linkRooms(state, left, right) {
  const first = state.rooms[left];
  const second = state.rooms[right];
  first.links.push(right);
  first.links.sort();
  second.links.push(left);
  second.links.sort();
}

function linkCapacityOk(state, rid) {
  return state.rooms[rid].links.length < parser.MAX_LINKS;
}

module.exports = {
  newState,
  newHero,
  newRoom,
  cloneRoom,
  snapshot,
  restore,
  roomCount,
  lookup,
  roomExists,
  allIds,
  canAddRoom,
  addRoom,
  removeRoom,
  linked,
  linkRooms,
  linkCapacityOk,
};
