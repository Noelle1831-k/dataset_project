"use strict";

// Id-indexed room repository bound to a single player run.

const { ROOM_LIMIT, DEFAULT_MAXHP, DEFAULT_FOCUS, STATE_SOLVED, STATE_OPEN } = require("./domain");
const { copyRoom } = require("./domain");

function createRegistry() {
  const rooms = new Map();
  const player = {
    maxhp: DEFAULT_MAXHP,
    focusCap: DEFAULT_FOCUS,
    hp: DEFAULT_MAXHP,
    focus: DEFAULT_FOCUS,
    score: 0,
    turns: 0,
  };
  let initialized = false;

  function reset(maxhp, focus) {
    rooms.clear();
    player.maxhp = maxhp;
    player.focusCap = focus;
    player.hp = maxhp;
    player.focus = focus;
    player.score = 0;
    player.turns = 0;
    initialized = true;
  }

  function isFull() {
    return rooms.size >= ROOM_LIMIT;
  }

  function add(room) {
    if (rooms.has(room.id)) return false;
    rooms.set(room.id, room);
    return true;
  }

  function get(rid) {
    return rooms.get(rid);
  }

  function ordered() {
    return Array.from(rooms.values()).sort((left, right) => (left.id < right.id ? -1 : 1));
  }

  function counts() {
    let solved = 0;
    let open = 0;
    let locked = 0;
    for (const room of rooms.values()) {
      if (room.state === STATE_SOLVED) solved += 1;
      else if (room.state === STATE_OPEN) open += 1;
      else locked += 1;
    }
    return [solved, open, locked];
  }

  function snapshot() {
    const roomCopy = new Map();
    for (const [rid, room] of rooms.entries()) {
      roomCopy.set(rid, copyRoom(room));
    }
    return {
      maxhp: player.maxhp,
      focusCap: player.focusCap,
      hp: player.hp,
      focus: player.focus,
      score: player.score,
      turns: player.turns,
      rooms: roomCopy,
    };
  }

  function restore(snap) {
    player.maxhp = snap.maxhp;
    player.focusCap = snap.focusCap;
    player.hp = snap.hp;
    player.focus = snap.focus;
    player.score = snap.score;
    player.turns = snap.turns;
    rooms.clear();
    for (const [rid, room] of snap.rooms.entries()) {
      rooms.set(rid, copyRoom(room));
    }
    initialized = true;
  }

  return {
    rooms,
    player,
    isInit: () => initialized,
    reset,
    isFull,
    add,
    get,
    ordered,
    counts,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
