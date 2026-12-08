"use strict";

// Predicate scans, deterministic multi-key ordering and top-K selection.
const SORT_MODES = ["score", "kos", "hp", "id"];
const STATUS_MODES = ["any", "alive", "ko"];

function compareIds(left, right) {
  return left < right ? -1 : left > right ? 1 : 0;
}

function filterPlayers(players, role, status, minScore, minHp, maxHp) {
  const selected = [];
  for (const player of players) {
    if (role !== null && player.role !== role) {
      continue;
    }
    if (status === "alive" && player.hp <= 0) {
      continue;
    }
    if (status === "ko" && player.hp > 0) {
      continue;
    }
    if (minScore !== null && player.score < minScore) {
      continue;
    }
    if (minHp !== null && player.hp < minHp) {
      continue;
    }
    if (maxHp !== null && player.hp > maxHp) {
      continue;
    }
    selected.push(player);
  }
  return selected;
}

function comparePlayers(mode) {
  if (mode === "kos") {
    return (left, right) => (right.kos - left.kos)
      || (right.score - left.score) || (right.wins - left.wins)
      || compareIds(left.pid, right.pid);
  }
  if (mode === "hp") {
    return (left, right) => (right.hp - left.hp)
      || (right.maxHp - left.maxHp) || (right.score - left.score)
      || compareIds(left.pid, right.pid);
  }
  if (mode === "id") {
    return (left, right) => compareIds(left.pid, right.pid);
  }
  return (left, right) => (right.score - left.score)
    || (right.kos - left.kos) || (right.wins - left.wins)
    || compareIds(left.pid, right.pid);
}

function sortPlayers(players, mode) {
  return Array.from(players).sort(comparePlayers(mode));
}

function topK(players, limit, mode) {
  const ordered = sortPlayers(players, mode);
  if (limit === null || limit > ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

function leaderboard(players, limit) {
  return topK(players, limit, "score");
}

module.exports = { SORT_MODES, STATUS_MODES, filterPlayers, sortPlayers,
  topK, leaderboard };
