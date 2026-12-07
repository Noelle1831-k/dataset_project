"use strict";

// Threat ranking with deterministic descending keys and ascending id.

const { inRange, parseInteger } = require("./parser");

function threat(enemy) {
  return enemy.hp * enemy.atk;
}

function rankCompare(left, right) {
  const leftThreat = threat(left);
  const rightThreat = threat(right);
  if (leftThreat !== rightThreat) {
    return rightThreat - leftThreat;
  }
  if (left.hp !== right.hp) {
    return right.hp - left.hp;
  }
  if (left.eid < right.eid) {
    return -1;
  }
  if (left.eid > right.eid) {
    return 1;
  }
  return 0;
}

function topEnemies(game, args) {
  if (args.length !== 1) {
    return { lines: null, error: "ARG" };
  }
  const k = parseInteger(args[0]);
  if (k === null) {
    return { lines: null, error: "ARG" };
  }
  if (!inRange(k, 1, 200)) {
    return { lines: null, error: "RANGE" };
  }
  const pool = game.enemies.slice();
  pool.sort(rankCompare);
  const shown = pool.slice(0, k);
  const rows = [`OK TOP k=${k} n=${shown.length}`];
  let position = 1;
  for (const enemy of shown) {
    rows.push(
      `R ${position} id=${enemy.eid} threat=${threat(enemy)} ` +
        `hp=${enemy.hp} atk=${enemy.atk}`
    );
    position += 1;
  }
  return { lines: rows, error: null };
}

module.exports = { threat, rankCompare, topEnemies };
