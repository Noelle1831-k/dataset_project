"use strict";

// Filtering, wave scans and deterministic enemy listing.

const { inRange, parseInteger } = require("./parser");

function collect(game, wave) {
  if (wave <= 0) {
    return game.enemies.slice();
  }
  const selected = [];
  for (const enemy of game.enemies) {
    if (enemy.wave === wave) {
      selected.push(enemy);
    }
  }
  return selected;
}

function orderForListing(units) {
  units.sort((left, right) => {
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
  });
  return units;
}

function listEnemies(game, args) {
  if (args.length !== 1) {
    return { lines: null, error: "ARG" };
  }
  const scope = args[0];
  let wave = 0;
  if (scope !== "ALL") {
    wave = parseInteger(scope);
    if (wave === null) {
      return { lines: null, error: "ARG" };
    }
    if (!inRange(wave, 1, game.maxWaves)) {
      return { lines: null, error: "RANGE" };
    }
  }
  const chosen = collect(game, wave);
  orderForListing(chosen);
  const rows = [`OK LIST scope=${scope} count=${chosen.length}`];
  for (const enemy of chosen) {
    rows.push(
      `ENEMY id=${enemy.eid} type=${enemy.etype} hp=${enemy.hp} ` +
        `max_hp=${enemy.maxHp} atk=${enemy.atk} wave=${enemy.wave}`
    );
  }
  return { lines: rows, error: null };
}

module.exports = { collect, orderForListing, listEnemies };
