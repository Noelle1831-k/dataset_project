"use strict";

const {
  ALIVE,
  DOWN,
  TEAMS,
  WEAPON_NAMES,
} = require("./domain");
const {
  ProtocolError,
  ensureOptions,
  readChoice,
  readInt,
} = require("./lexer");

function renderPlayer(player) {
  return `id=${player.id} name=${player.name} team=${player.team} ` +
    `weapon=${player.weapon} hp=${player.hp} atk=${player.atk} ` +
    `armor=${player.armor} status=${player.status} score=${player.score} ` +
    `kills=${player.kills} credits=${player.credits}`;
}

function optionalInt(opts, key, low, high, fallback) {
  return key in opts ? readInt(opts, key, low, high) : fallback;
}

function scoreOrder(left, right) {
  if (left.score !== right.score) return right.score - left.score;
  if (left.kills !== right.kills) return right.kills - left.kills;
  return left.id - right.id;
}

function nameOrder(left, right) {
  if (left.name < right.name) return -1;
  if (left.name > right.name) return 1;
  return left.id - right.id;
}

function createSearch(registry) {
  function filtered(opts) {
    ensureOptions(opts, [
      "team", "weapon", "status", "min_score", "max_score", "sort", "limit",
    ]);
    const team = readChoice(opts, "team", TEAMS, false);
    const weapon = readChoice(opts, "weapon", WEAPON_NAMES, false);
    const status = readChoice(opts, "status", [ALIVE, DOWN], false);
    const minimum = optionalInt(opts, "min_score", 0, 999999, 0);
    const maximum = optionalInt(opts, "max_score", 0, 999999, 999999);
    const mode = readChoice(opts, "sort", ["score", "id", "name"], false) || "score";
    const limit = optionalInt(opts, "limit", 1, 48, 48);
    if (minimum > maximum) throw new ProtocolError("RANGE");
    let rows = registry.allPlayers().filter((player) => {
      if (team !== undefined && player.team !== team) return false;
      if (weapon !== undefined && player.weapon !== weapon) return false;
      if (status !== undefined && player.status !== status) return false;
      return player.score >= minimum && player.score <= maximum;
    });
    if (mode === "score") rows.sort(scoreOrder);
    else if (mode === "id") rows.sort((left, right) => left.id - right.id);
    else rows.sort(nameOrder);
    rows = rows.slice(0, limit);
    return [`FILTER count=${rows.length}`, ...rows.map(renderPlayer)];
  }

  function leaderboard(opts) {
    ensureOptions(opts, ["k", "team"]);
    const team = readChoice(opts, "team", TEAMS, false);
    const k = optionalInt(opts, "k", 1, 20, 5);
    const rows = registry.allPlayers()
      .filter((player) => team === undefined || player.team === team)
      .sort(scoreOrder)
      .slice(0, k);
    const lines = [`LEADERBOARD count=${rows.length}`];
    rows.forEach((player, index) => {
      lines.push(`rank=${index + 1} id=${player.id} name=${player.name} ` +
        `team=${player.team} score=${player.score} kills=${player.kills} ` +
        `status=${player.status}`);
    });
    return lines;
  }

  return { filtered, leaderboard };
}

module.exports = { createSearch, renderPlayer };
