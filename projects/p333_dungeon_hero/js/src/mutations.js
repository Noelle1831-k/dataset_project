"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function fail(code) {
  return "ERR " + code;
}

function lootRoom(hero, room) {
  hero.gold += room.gold;
  room.gold = 0;
  if (room.key !== 0) {
    hero.keys += 1;
    room.key = 0;
  }
  room.cleared = 1;
}

const FIELD_BOUNDS = {
  depth: [1, 99],
  ehp: [0, 9999],
  eatk: [0, 999],
  gold: [0, 9999],
  key: [0, 1],
  hidden: [0, 1],
};

function roomAdd(state, args) {
  if (args.length !== 7) {
    return fail("BAD_CMD");
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    return fail("BAD_ARG");
  }
  if (!store.canAddRoom(state)) {
    return fail("CAPACITY");
  }
  if (store.roomExists(state, rid)) {
    return fail("ROOM_EXISTS");
  }
  const depth = parser.inRange(args[1], 1, 99);
  const ehp = parser.inRange(args[2], 0, 9999);
  const eatk = parser.inRange(args[3], 0, 999);
  const gold = parser.inRange(args[4], 0, 9999);
  const key = parser.validFlag(args[5]);
  const hidden = parser.validFlag(args[6]);
  if (depth === null || ehp === null || eatk === null || gold === null) {
    return fail("BAD_ARG");
  }
  if (key === null || hidden === null) {
    return fail("BAD_ARG");
  }
  history.push(state);
  store.addRoom(state, store.newRoom(rid, depth, ehp, eatk, gold, key, hidden));
  return "OK ROOM ADD " + rid;
}

function roomSet(state, args) {
  if (args.length !== 3) {
    return fail("BAD_CMD");
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    return fail("BAD_ARG");
  }
  const room = store.lookup(state, rid);
  if (room === null) {
    return fail("ROOM_NOT_FOUND");
  }
  const field = args[1].toLowerCase();
  if (!Object.prototype.hasOwnProperty.call(FIELD_BOUNDS, field)) {
    return fail("BAD_FIELD");
  }
  const bounds = FIELD_BOUNDS[field];
  const value = parser.inRange(args[2], bounds[0], bounds[1]);
  if (value === null) {
    return fail("BAD_ARG");
  }
  history.push(state);
  room[field] = value;
  if (field === "ehp") {
    if (value > room.emax) {
      room.emax = value;
    }
    room.cleared = value === 0 ? 1 : 0;
  }
  return "OK ROOM SET " + rid + " " + field + "=" + value;
}

function roomDel(state, args) {
  if (args.length !== 1) {
    return fail("BAD_CMD");
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    return fail("BAD_ARG");
  }
  if (!store.roomExists(state, rid)) {
    return fail("ROOM_NOT_FOUND");
  }
  if (state.hero.room === rid) {
    return fail("HERO_PRESENT");
  }
  history.push(state);
  store.removeRoom(state, rid);
  return "OK ROOM DEL " + rid;
}

function roomLink(state, args) {
  if (args.length !== 2) {
    return fail("BAD_CMD");
  }
  const left = args[0];
  const right = args[1];
  if (!parser.validId(left) || !parser.validId(right)) {
    return fail("BAD_ARG");
  }
  if (left === right) {
    return fail("SELF_LINK");
  }
  if (!store.roomExists(state, left) || !store.roomExists(state, right)) {
    return fail("ROOM_NOT_FOUND");
  }
  if (store.linked(store.lookup(state, left), right)) {
    return fail("LINK_EXISTS");
  }
  if (!store.linkCapacityOk(state, left) || !store.linkCapacityOk(state, right)) {
    return fail("CAPACITY");
  }
  history.push(state);
  store.linkRooms(state, left, right);
  return "OK ROOM LINK " + left + " " + right;
}

function runRoom(state, args) {
  if (state.hero === null) {
    return fail("NO_INIT");
  }
  if (state.hero.alive === 0) {
    return fail("HERO_DEAD");
  }
  if (args.length === 0) {
    return fail("BAD_CMD");
  }
  const op = args[0].toUpperCase();
  const rest = args.slice(1);
  if (op === "ADD") {
    return roomAdd(state, rest);
  }
  if (op === "SET") {
    return roomSet(state, rest);
  }
  if (op === "DEL") {
    return roomDel(state, rest);
  }
  if (op === "LINK") {
    return roomLink(state, rest);
  }
  return fail("BAD_CMD");
}

function reachable(state, hero, room) {
  if (hero.room === "entrance") {
    return room.depth === 1;
  }
  return store.linked(store.lookup(state, hero.room), room.id);
}

function move(state, args) {
  const hero = state.hero;
  if (args.length !== 1) {
    return fail("BAD_CMD");
  }
  if (hero.alive === 0) {
    return fail("HERO_DEAD");
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    return fail("BAD_ARG");
  }
  if (!store.roomExists(state, rid)) {
    return fail("ROOM_NOT_FOUND");
  }
  if (hero.room === rid) {
    return fail("BAD_ARG");
  }
  const room = store.lookup(state, rid);
  if (!reachable(state, hero, room)) {
    return fail("NO_LINK");
  }
  if (room.hidden !== 0 && hero.keys < 1) {
    return fail("LOCKED");
  }
  history.push(state);
  if (room.hidden !== 0) {
    hero.keys -= 1;
  }
  hero.room = rid;
  if (room.ehp === 0) {
    lootRoom(hero, room);
  }
  let line = "OK MOVE " + rid + " gold=" + hero.gold;
  line += " keys=" + hero.keys + " hp=" + hero.hp;
  return line;
}

function fight(state, args) {
  const hero = state.hero;
  if (args.length !== 0) {
    return fail("BAD_CMD");
  }
  if (hero.alive === 0) {
    return fail("HERO_DEAD");
  }
  if (hero.room === "entrance") {
    return fail("NOT_IN_ROOM");
  }
  const room = store.lookup(state, hero.room);
  if (room === null) {
    return fail("ROOM_NOT_FOUND");
  }
  if (room.ehp <= 0) {
    return fail("NO_ENEMY");
  }
  history.push(state);
  let rounds = 0;
  while (room.ehp > 0) {
    rounds += 1;
    room.ehp -= hero.atk;
    if (room.ehp <= 0) {
      room.ehp = 0;
      break;
    }
    let damage = room.eatk - hero.def;
    if (damage < 1) {
      damage = 1;
    }
    hero.hp -= damage;
    if (hero.hp <= 0) {
      hero.hp = 0;
      hero.alive = 0;
      return "OK FIGHT LOSE rounds=" + rounds + " hp=0";
    }
  }
  room.cleared = 1;
  lootRoom(hero, room);
  let line = "OK FIGHT WIN rounds=" + rounds + " hp=" + hero.hp;
  line += " gold=" + hero.gold + " keys=" + hero.keys;
  return line;
}

module.exports = {
  fail,
  lootRoom,
  FIELD_BOUNDS,
  roomAdd,
  roomSet,
  roomDel,
  roomLink,
  runRoom,
  reachable,
  move,
  fight,
};
