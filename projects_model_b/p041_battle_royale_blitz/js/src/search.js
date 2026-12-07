"use strict";

const { DomainError, WEAPONS, TEAMS, STATUSES, playerStatus, playerScore } = require("./domain");
const { decodeInt, decodeText, ensureArgs } = require("./lexer");

function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function validateFilters(args, allowed) {
  ensureArgs(args, allowed);
  const team = decodeText(args, "team");
  const weapon = decodeText(args, "weapon");
  if (team !== null && !TEAMS.includes(team)) throw new DomainError("ARG");
  if (weapon !== null && !WEAPONS[weapon]) throw new DomainError("ARG");
  return { team, weapon };
}

function compareFilter(left, right, radius, order) {
  if (order === "score") {
    const delta = playerScore(right, radius) - playerScore(left, radius);
    if (delta !== 0) return delta;
  } else if (order === "hp") {
    const delta = right.hp - left.hp;
    if (delta !== 0) return delta;
  }
  return compareId(left, right);
}

function compareTop(left, right, radius, order) {
  if (order === "kills") {
    const delta = right.kills - left.kills;
    if (delta !== 0) return delta;
    const scoreDelta = playerScore(right, radius) - playerScore(left, radius);
    if (scoreDelta !== 0) return scoreDelta;
  } else if (order === "hp") {
    const delta = right.hp - left.hp || right.armor - left.armor;
    if (delta !== 0) return delta;
  } else {
    const delta = playerScore(right, radius) - playerScore(left, radius);
    if (delta !== 0) return delta;
    const killDelta = right.kills - left.kills;
    if (killDelta !== 0) return killDelta;
  }
  return compareId(left, right);
}

function filterPlayers(registry, args, radius) {
  const allowed = ["mode", "team", "weapon", "status", "minhp", "maxhp", "sort", "limit"];
  const { team, weapon } = validateFilters(args, allowed);
  const status = decodeText(args, "status", "alive");
  if (!STATUSES.includes(status)) throw new DomainError("ARG");
  const minhp = decodeInt(args, "minhp", 0);
  const maxhp = decodeInt(args, "maxhp", 150);
  const sort = decodeText(args, "sort", "id");
  const limit = decodeInt(args, "limit", 10);
  if (minhp < 0 || minhp > 150 || maxhp < 0 || maxhp > 150 || minhp > maxhp) {
    throw new DomainError("ARG");
  }
  if (!["id", "score", "hp"].includes(sort) || limit < 1 || limit > 100) {
    throw new DomainError("ARG");
  }
  const rows = registry.allSorted().filter((player) => {
    if (team !== null && player.team !== team) return false;
    if (weapon !== null && player.weapon !== weapon) return false;
    if (status !== "all" && playerStatus(player) !== status) return false;
    return player.hp >= minhp && player.hp <= maxhp;
  });
  rows.sort((left, right) => compareFilter(left, right, radius, sort));
  return rows.slice(0, limit);
}

function topPlayers(registry, args, radius) {
  const allowed = ["mode", "top", "sort", "status", "team", "weapon"];
  const { team, weapon } = validateFilters(args, allowed);
  const top = decodeInt(args, "top", 3);
  const sort = decodeText(args, "sort", "score");
  const status = decodeText(args, "status", "alive");
  if (top < 1 || top > 20 || !["score", "kills", "hp"].includes(sort)) {
    throw new DomainError("ARG");
  }
  if (!["alive", "all"].includes(status)) throw new DomainError("ARG");
  const rows = registry.allSorted().filter((player) => {
    if (status === "alive" && player.hp <= 0) return false;
    if (team !== null && player.team !== team) return false;
    if (weapon !== null && player.weapon !== weapon) return false;
    return true;
  });
  rows.sort((left, right) => compareTop(left, right, radius, sort));
  return rows.slice(0, top);
}

module.exports = { filterPlayers, topPlayers, compareId };
