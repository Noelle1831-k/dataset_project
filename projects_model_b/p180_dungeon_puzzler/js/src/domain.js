"use strict";

// Domain entities, puzzle room invariants and clamped resource math.

const TIER_MIN = 1;
const TIER_MAX = 5;
const REWARD_MIN = 10;
const REWARD_MAX = 900;
const COST_MIN = 1;
const COST_MAX = 25;

const HINT_COST = 3;
const HINT_MAX = 5;
const PENALTY_STEP = 25;
const ROOM_LIMIT = 128;
const JOURNAL_CAP = 128;

const STATE_LOCKED = "LOCKED";
const STATE_OPEN = "OPEN";
const STATE_SOLVED = "SOLVED";
const STATES = [STATE_LOCKED, STATE_OPEN, STATE_SOLVED];

const DEFAULT_MAXHP = 100;
const DEFAULT_FOCUS = 20;

function createRoom(rid, tier, reward, cost) {
  return {
    id: rid,
    tier: tier,
    reward: reward,
    cost: cost,
    state: STATE_LOCKED,
    hints: 0,
    payout: 0,
  };
}

function copyRoom(room) {
  return {
    id: room.id,
    tier: room.tier,
    reward: room.reward,
    cost: room.cost,
    state: room.state,
    hints: room.hints,
    payout: room.payout,
  };
}

function payoutFor(reward, hints) {
  return Math.floor((reward * 100) / (100 + PENALTY_STEP * hints));
}

function makeRoom(rid, tier, reward, cost) {
  if (tier < TIER_MIN || tier > TIER_MAX) return null;
  if (reward < REWARD_MIN || reward > REWARD_MAX) return null;
  if (cost < COST_MIN || cost > COST_MAX) return null;
  return createRoom(rid, tier, reward, cost);
}

function clamp(value, low, high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

module.exports = {
  TIER_MIN,
  TIER_MAX,
  REWARD_MIN,
  REWARD_MAX,
  COST_MIN,
  COST_MAX,
  HINT_COST,
  HINT_MAX,
  PENALTY_STEP,
  ROOM_LIMIT,
  JOURNAL_CAP,
  STATE_LOCKED,
  STATE_OPEN,
  STATE_SOLVED,
  STATES,
  DEFAULT_MAXHP,
  DEFAULT_FOCUS,
  createRoom,
  copyRoom,
  payoutFor,
  makeRoom,
  clamp,
};
