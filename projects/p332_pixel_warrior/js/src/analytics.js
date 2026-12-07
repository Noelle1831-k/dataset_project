"use strict";

// Integer-only aggregate statistics and player state summaries.

function totalHp(game) {
  let total = 0;
  for (const enemy of game.enemies) {
    total = total + enemy.hp;
  }
  return total;
}

function totalAtk(game) {
  let total = 0;
  for (const enemy of game.enemies) {
    total = total + enemy.atk;
  }
  return total;
}

function maxThreat(game) {
  let peak = 0;
  for (const enemy of game.enemies) {
    const value = enemy.hp * enemy.atk;
    if (value > peak) {
      peak = value;
    }
  }
  return peak;
}

function medianHp(game) {
  const values = [];
  for (const enemy of game.enemies) {
    values.push(enemy.hp);
  }
  values.sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function weaponTotal(game) {
  let total = 0;
  for (const name of Object.keys(game.weapons)) {
    total = total + game.weapons[name];
  }
  return total;
}

function stateLines(game, depth) {
  const line =
    `OK STATE wave=${game.wave} max_waves=${game.maxWaves} hp=${game.hp} ` +
    `atk=${game.atk} score=${game.score} coins=${game.coins} ` +
    `enemies=${game.enemies.length} mode=${game.mode()} undo=${depth}`;
  return [line];
}

function statsLines(game, depth) {
  const count = game.enemies.length;
  const hpTotal = totalHp(game);
  const atkTotal = totalAtk(game);
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(hpTotal / count);
  }
  const line =
    `OK STATS n=${count} total_hp=${hpTotal} total_atk=${atkTotal} ` +
    `mean_hp=${mean} median_hp=${medianHp(game)} max_threat=${maxThreat(game)} ` +
    `score=${game.score} coins=${game.coins} weapons=${weaponTotal(game)} ` +
    `undo=${depth}`;
  return [line];
}

module.exports = {
  totalHp,
  totalAtk,
  maxThreat,
  medianHp,
  weaponTotal,
  stateLines,
  statsLines,
};
