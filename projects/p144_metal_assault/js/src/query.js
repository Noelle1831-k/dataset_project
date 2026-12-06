"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function soldierReport(world, sid) {
  const soldier = store.findSoldier(world, sid);
  if (soldier === null) {
    return parser.err("NOT_FOUND");
  }
  return "SOLDIER id=" + soldier.id + " hp=" + soldier.hp + " ammo=" + soldier.ammo +
    " tier=" + soldier.tier + " score=" + soldier.score + " shots=" + soldier.shots +
    " kills=" + soldier.kills;
}

function enemyReport(world, eid) {
  const enemy = store.findEnemy(world, eid);
  if (enemy === null) {
    return parser.err("NOT_FOUND");
  }
  const status = enemy.alive ? "ALIVE" : "DEAD";
  return "ENEMY id=" + enemy.id + " hp=" + enemy.hp + " max=" + enemy.maxhp +
    " threat=" + enemy.threat + " armor=" + enemy.armor + " status=" + status;
}

function listReport(world) {
  const living = store.livingEnemies(world);
  const ordered = ranking.sortContacts(living);
  const lines = ["LIST count=" + ordered.length];
  for (let i = 0; i < ordered.length; i += 1) {
    const e = ordered[i];
    lines.push("CONTACT id=" + e.id + " hp=" + e.hp + " threat=" + e.threat +
      " armor=" + e.armor);
  }
  return lines.join("\n");
}

function stateReport(world) {
  const living = store.livingEnemies(world);
  const kills = store.squadKills(world);
  const score = store.squadScore(world);
  return "STATE soldiers=" + world.soldiers.length + " alive_enemies=" + living.length +
    " total_enemies=" + world.enemies.length + " funds=" + world.funds +
    " kills=" + kills + " score=" + score;
}

function dispatch(world, tokens) {
  if (tokens.length < 2) {
    return parser.err("ARGS");
  }
  const sub = tokens[1].toUpperCase();
  if (sub === "SOLDIER") {
    if (tokens.length !== 3) {
      return parser.err("ARGS");
    }
    const sid = parser.argInt(tokens, 2);
    if (!sid.ok) {
      return parser.err("ARGS");
    }
    return soldierReport(world, sid.value);
  }
  if (sub === "ENEMY") {
    if (tokens.length !== 3) {
      return parser.err("ARGS");
    }
    const eid = parser.argInt(tokens, 2);
    if (!eid.ok) {
      return parser.err("ARGS");
    }
    return enemyReport(world, eid.value);
  }
  if (sub === "LIST") {
    if (tokens.length !== 2) {
      return parser.err("ARGS");
    }
    return listReport(world);
  }
  if (sub === "RANK") {
    if (tokens.length !== 3) {
      return parser.err("ARGS");
    }
    const k = parser.argInt(tokens, 2);
    if (!k.ok) {
      return parser.err("ARGS");
    }
    if (!parser.inRange(k.value, 1, 20)) {
      return parser.err("RANGE");
    }
    return ranking.rankReport(world, k.value);
  }
  if (sub === "STATE") {
    if (tokens.length !== 2) {
      return parser.err("ARGS");
    }
    return stateReport(world);
  }
  return parser.err("ARGS");
}

module.exports = { soldierReport, enemyReport, listReport, stateReport, dispatch };
