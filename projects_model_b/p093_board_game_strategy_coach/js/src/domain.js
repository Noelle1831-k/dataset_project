"use strict";

const ROLE_BONUS = { 1: 7, 2: 12, 3: 5, 4: 9 };
const ROLE_NAME = { 1: "DIPLOMAT", 2: "BUILDER", 3: "RAIDER", 4: "SCOUT" };
const CAPACITY = 12;

function makePlayer(ident, role, pos, res, goal) {
  if (!Object.prototype.hasOwnProperty.call(ROLE_BONUS, role)) return null;
  if (pos < 0 || pos > 23 || res < 0 || res > 1000 || goal < 0 || goal > 100) return null;
  return { ident, role, pos, res, goal };
}

function scorePlayer(player, target) {
  let raw = player.pos * 11 + player.res * 2 + player.goal * 37 + ROLE_BONUS[player.role];
  if (player.goal >= target) raw += 100;
  return Math.min(9999, raw);
}

function statusOf(player, target) {
  if (player.goal >= target) return "WINNING";
  if (player.pos >= 18 && player.res >= 250) return "PRESSURE";
  if (player.pos >= 12) return "MIDGAME";
  return "OPENING";
}

function advise(player, target) {
  if (player.goal >= target) return { action: "HOLD", reason: "GOAL_MET" };
  if (player.res >= 250) return { action: "BUILD", reason: "RESERVE_READY" };
  if (player.pos % 3 === 0) return { action: "SCOUT", reason: "SCOUT_ROUTE" };
  return { action: "ADVANCE", reason: "ADVANCE_LINE" };
}

function changed(player, pos, res, goal) {
  return makePlayer(player.ident, player.role,
    pos === undefined ? player.pos : pos,
    res === undefined ? player.res : res,
    goal === undefined ? player.goal : goal);
}

function roleLabel(role) {
  return ROLE_NAME[role];
}

module.exports = { ROLE_BONUS, ROLE_NAME, CAPACITY, makePlayer, scorePlayer, statusOf, advise, changed, roleLabel };
