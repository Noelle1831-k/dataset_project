"use strict";

// Stateful dungeon operations expressed as registry + journal transitions.

const {
  HINT_COST,
  HINT_MAX,
  STATE_LOCKED,
  STATE_OPEN,
  STATE_SOLVED,
  clamp,
  makeRoom,
  payoutFor,
} = require("./domain");
const { argInt } = require("./lexer");

const NOT_INIT = "ERR STATE not_init";

function applyRoom(registry, journal, args) {
  if (!registry.isInit()) return NOT_INIT;
  if (registry.isFull()) return "ERR ROOM_LIMIT";
  const rid = args.id;
  if (registry.get(rid) !== undefined) return "ERR DUP id=" + rid;
  const tier = argInt(args, "tier", 1);
  const reward = argInt(args, "reward", 10);
  const cost = argInt(args, "cost", 1);
  const room = makeRoom(rid, tier, reward, cost);
  if (room === null) return "ERR ARG room";
  journal.record(registry.snapshot());
  registry.add(room);
  return "OK ROOM id=" + rid + " tier=" + tier + " reward=" + reward + " cost=" + cost;
}

function applyEnter(registry, journal, args) {
  if (!registry.isInit()) return NOT_INIT;
  const rid = args.room;
  const room = registry.get(rid);
  if (room === undefined) return "ERR NO_ROOM id=" + rid;
  if (room.state !== STATE_LOCKED) return "ERR ROOM_STATE id=" + rid + " state=" + room.state;
  const player = registry.player;
  if (player.focus < room.cost) {
    return "ERR FOCUS need=" + room.cost + " have=" + player.focus;
  }
  journal.record(registry.snapshot());
  player.focus -= room.cost;
  room.state = STATE_OPEN;
  player.turns += 1;
  return "OK ENTER id=" + rid + " focus=" + player.focus;
}

function applyHint(registry, journal, args) {
  if (!registry.isInit()) return NOT_INIT;
  const rid = args.room;
  const room = registry.get(rid);
  if (room === undefined) return "ERR NO_ROOM id=" + rid;
  if (room.state !== STATE_OPEN) return "ERR ROOM_STATE id=" + rid + " state=" + room.state;
  if (room.hints >= HINT_MAX) return "ERR HINT_LIMIT id=" + rid;
  const player = registry.player;
  if (player.focus < HINT_COST) {
    return "ERR FOCUS need=" + HINT_COST + " have=" + player.focus;
  }
  journal.record(registry.snapshot());
  room.hints += 1;
  player.focus -= HINT_COST;
  player.turns += 1;
  return "OK HINT id=" + rid + " hints=" + room.hints + " focus=" + player.focus;
}

function applySolve(registry, journal, args) {
  if (!registry.isInit()) return NOT_INIT;
  const rid = args.room;
  const room = registry.get(rid);
  if (room === undefined) return "ERR NO_ROOM id=" + rid;
  if (room.state !== STATE_OPEN) return "ERR ROOM_STATE id=" + rid + " state=" + room.state;
  const payout = payoutFor(room.reward, room.hints);
  const player = registry.player;
  journal.record(registry.snapshot());
  room.payout = payout;
  room.state = STATE_SOLVED;
  player.score += payout;
  player.focus = clamp(player.focus + 2, 0, player.focusCap);
  player.hp = clamp(player.hp + room.tier * 2, 0, player.maxhp);
  player.turns += 1;
  const solved = registry.counts()[0];
  return (
    "OK SOLVE id=" + rid + " payout=" + payout + " score=" + player.score + " solved=" + solved
  );
}

module.exports = { NOT_INIT, applyRoom, applyEnter, applyHint, applySolve };
