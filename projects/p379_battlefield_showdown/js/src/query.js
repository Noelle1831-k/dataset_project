"use strict";

const { isAlive } = require("./store");

function aliveUnits(arena) {
  return arena.order.filter(isAlive);
}

function teamUnits(arena, team) {
  return arena.order.filter((unit) => unit.team === team);
}

function teamAlive(arena, team) {
  return arena.order.filter((unit) => unit.team === team && isAlive(unit));
}

function byUid(left, right) {
  if (left.uid < right.uid) {
    return -1;
  }
  if (left.uid > right.uid) {
    return 1;
  }
  return 0;
}

function cmdList(arena, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const team = tokens[1].toUpperCase();
  if (team !== "A" && team !== "B") {
    return ["ERR ARG"];
  }
  const rows = teamAlive(arena, team).sort(byUid);
  const lines = ["OK LIST " + team + " " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    const unit = rows[i];
    lines.push(unit.uid + " " + String(unit.hp) + " " + String(unit.atk) + " "
      + String(unit.kills));
  }
  return lines;
}

function cmdState(arena, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const lines = ["OK STATE " + String(arena.order.length)];
  for (let i = 0; i < arena.order.length; i += 1) {
    const unit = arena.order[i];
    const status = isAlive(unit) ? "ALIVE" : "DEAD";
    lines.push(unit.uid + " " + unit.team + " " + String(unit.hp) + " "
      + String(unit.maxHp) + " " + String(unit.atk) + " " + String(unit.kills) + " " + status);
  }
  return lines;
}

module.exports = { aliveUnits, teamUnits, teamAlive, cmdList, cmdState };
