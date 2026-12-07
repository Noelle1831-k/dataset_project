"use strict";

// Combat transitions: spawn, strike, upgrade and wave retreat.

const { inRange, oneOf, parseInteger, validId } = require("./parser");
const {
  Enemy,
  MAX_ENEMIES,
  MAX_LEVEL,
  TYPE_BASE,
  TYPES,
  WEAPONS,
} = require("./store");

function spawn(game, args) {
  if (args.length !== 4) {
    return { lines: null, error: "ARG" };
  }
  if (game.hp <= 0) {
    return { lines: null, error: "DEAD" };
  }
  const [eid, etype, hpText, atkText] = args;
  if (!validId(eid)) {
    return { lines: null, error: "ARG" };
  }
  if (!oneOf(etype, TYPES)) {
    return { lines: null, error: "TYPE" };
  }
  const hp = parseInteger(hpText);
  if (hp === null) {
    return { lines: null, error: "ARG" };
  }
  if (!inRange(hp, 1, 10000)) {
    return { lines: null, error: "RANGE" };
  }
  const atk = parseInteger(atkText);
  if (atk === null) {
    return { lines: null, error: "ARG" };
  }
  if (!inRange(atk, 0, 1000)) {
    return { lines: null, error: "RANGE" };
  }
  if (game.findIndex(eid) >= 0) {
    return { lines: null, error: "ID" };
  }
  if (game.enemies.length >= MAX_ENEMIES) {
    return { lines: null, error: "FULL" };
  }
  game.add(new Enemy(eid, etype, hp, atk, game.wave));
  const line = `OK SPAWN id=${eid} wave=${game.wave} hp=${hp} atk=${atk}`;
  return { lines: [line], error: null };
}

function strike(game, args) {
  if (args.length !== 2) {
    return { lines: null, error: "ARG" };
  }
  if (game.hp <= 0) {
    return { lines: null, error: "DEAD" };
  }
  const [eid, powerText] = args;
  if (!validId(eid)) {
    return { lines: null, error: "ARG" };
  }
  const power = parseInteger(powerText);
  if (power === null) {
    return { lines: null, error: "ARG" };
  }
  if (!inRange(power, 1, 10000)) {
    return { lines: null, error: "RANGE" };
  }
  const enemy = game.get(eid);
  if (enemy === null) {
    return { lines: null, error: "NOTFOUND" };
  }
  const dmg = power + game.atk;
  enemy.hp = enemy.hp - dmg;
  let killed = 0;
  let left = enemy.hp;
  if (enemy.hp <= 0) {
    killed = 1;
    left = 0;
    const bounty = TYPE_BASE[enemy.etype] + Math.floor(enemy.maxHp / 5);
    game.score = game.score + bounty;
    game.coins = game.coins + bounty;
    game.removeAt(game.findIndex(eid));
  } else {
    game.hp = game.hp - enemy.atk;
    if (game.hp < 0) {
      game.hp = 0;
    }
  }
  const line = `OK STRIKE id=${eid} dmg=${dmg} left=${left} killed=${killed} hp=${game.hp} score=${game.score} coins=${game.coins}`;
  return { lines: [line], error: null };
}

function upgrade(game, args) {
  if (args.length !== 2) {
    return { lines: null, error: "ARG" };
  }
  if (game.hp <= 0) {
    return { lines: null, error: "DEAD" };
  }
  const [weapon, levelText] = args;
  if (!oneOf(weapon, WEAPONS)) {
    return { lines: null, error: "WEAPON" };
  }
  const level = parseInteger(levelText);
  if (level === null) {
    return { lines: null, error: "ARG" };
  }
  if (!inRange(level, 1, MAX_LEVEL)) {
    return { lines: null, error: "RANGE" };
  }
  const current = game.weapons[weapon];
  if (level !== current + 1) {
    return { lines: null, error: "LEVEL" };
  }
  const cost = 40 * level;
  if (game.coins < cost) {
    return { lines: null, error: "COINS" };
  }
  game.coins = game.coins - cost;
  game.weapons[weapon] = level;
  game.atk = game.atk + 3;
  const line = `OK UPGRADE weapon=${weapon} level=${level} atk=${game.atk} coins=${game.coins}`;
  return { lines: [line], error: null };
}

function wave(game, args) {
  if (args.length !== 0) {
    return { lines: null, error: "ARG" };
  }
  if (game.hp <= 0) {
    return { lines: null, error: "DEAD" };
  }
  if (game.wave >= game.maxWaves) {
    return { lines: null, error: "MAXWAVE" };
  }
  const engaged = game.enemies.length;
  let dmg = 0;
  for (const enemy of game.enemies) {
    dmg = dmg + enemy.atk;
  }
  game.hp = game.hp - dmg;
  if (game.hp < 0) {
    game.hp = 0;
  }
  game.wave = game.wave + 1;
  const line = `OK WAVE wave=${game.wave} engaged=${engaged} dmg=${dmg} hp=${game.hp} score=${game.score} coins=${game.coins}`;
  return { lines: [line], error: null };
}

module.exports = { spawn, strike, upgrade, wave };
