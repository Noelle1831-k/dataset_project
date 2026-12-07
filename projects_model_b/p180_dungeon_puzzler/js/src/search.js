"use strict";

// Predicate filtering, deterministic multi-key ordering and top-K slicing.

function matches(room, args) {
  if (args.state !== undefined && room.state !== args.state) return false;
  if (args.tier !== undefined && room.tier !== Number(args.tier)) return false;
  if (args.minreward !== undefined && room.reward < Number(args.minreward)) return false;
  if (args.id !== undefined && room.id !== args.id) return false;
  return true;
}

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function comparator(mode) {
  if (mode === "reward") {
    return (left, right) => {
      if (left.reward !== right.reward) return right.reward - left.reward;
      return compareIds(left, right);
    };
  }
  if (mode === "tier") {
    return (left, right) => {
      if (left.tier !== right.tier) return right.tier - left.tier;
      if (left.reward !== right.reward) return right.reward - left.reward;
      return compareIds(left, right);
    };
  }
  return compareIds;
}

function selectRooms(registry, args) {
  const mode = args.sort === undefined ? "id" : args.sort;
  const picked = Array.from(registry.rooms.values()).filter((room) => matches(room, args));
  picked.sort(comparator(mode));
  if (args.k !== undefined) {
    return picked.slice(0, Number(args.k));
  }
  return picked;
}

module.exports = { matches, selectRooms };
