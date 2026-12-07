"use strict";

const { err, inRange, kindIndex, moduleIndex, parseInteger, validId } = require("./parser");
const { MAX_ENEMIES, baseBounty, baseHp, findEnemy, setupLevel } = require("./store");

function handleInit(game, history, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  const level = parseInteger(tokens[1]);
  if (!inRange(level, 1, 50)) {
    return [err("RANGE")];
  }
  const count = setupLevel(game, level);
  history.clear();
  return ["OK INIT " + level + " " + count];
}

function handleSpawn(game, history, tokens) {
  if (tokens.length !== 7) {
    return [err("ARGS")];
  }
  const eid = tokens[1];
  const kind = kindIndex(tokens[2]);
  const x = parseInteger(tokens[3]);
  const y = parseInteger(tokens[4]);
  const hp = parseInteger(tokens[5]);
  const bounty = parseInteger(tokens[6]);
  if (!validId(eid)) {
    return [err("ARGS")];
  }
  if (kind < 0) {
    return [err("KIND")];
  }
  if (!inRange(x, -500, 500) || !inRange(y, -500, 500)) {
    return [err("RANGE")];
  }
  if (!inRange(hp, 1, 10000) || !inRange(bounty, 0, 10000)) {
    return [err("RANGE")];
  }
  if (findEnemy(game, eid) !== null) {
    return [err("DUP")];
  }
  if (game.enemies.length >= MAX_ENEMIES) {
    return [err("FULL")];
  }
  history.record(game);
  game.enemies.push({
    id: eid,
    kind: kind,
    x: x,
    y: y,
    hp: hp,
    bounty: bounty,
    alive: true,
  });
  return ["OK SPAWN " + eid];
}

function handleMove(game, history, tokens) {
  if (tokens.length !== 4) {
    return [err("ARGS")];
  }
  const eid = tokens[1];
  const dx = parseInteger(tokens[2]);
  const dy = parseInteger(tokens[3]);
  if (!validId(eid) || dx === null || dy === null) {
    return [err("ARGS")];
  }
  if (!inRange(dx, -50, 50) || !inRange(dy, -50, 50)) {
    return [err("RANGE")];
  }
  const enemy = findEnemy(game, eid);
  if (enemy === null || !enemy.alive) {
    return [err("NOTFOUND")];
  }
  const nx = enemy.x + dx;
  const ny = enemy.y + dy;
  if (!inRange(nx, -500, 500) || !inRange(ny, -500, 500)) {
    return [err("BOUNDS")];
  }
  history.record(game);
  enemy.x = nx;
  enemy.y = ny;
  return ["OK MOVE " + eid + " " + nx + " " + ny];
}

function handleFire(game, history, tokens) {
  if (tokens.length !== 4) {
    return [err("ARGS")];
  }
  const x = parseInteger(tokens[1]);
  const y = parseInteger(tokens[2]);
  const damage = parseInteger(tokens[3]);
  if (x === null || y === null || damage === null) {
    return [err("ARGS")];
  }
  if (!inRange(x, -500, 500) || !inRange(y, -500, 500)) {
    return [err("RANGE")];
  }
  if (!inRange(damage, 1, 5000)) {
    return [err("RANGE")];
  }
  history.record(game);
  game.shots += 1;
  const effective = damage + game.weapon * 5;
  let hits = 0;
  let destroyed = 0;
  for (const enemy of game.enemies) {
    if (!enemy.alive || enemy.x !== x || enemy.y !== y) {
      continue;
    }
    hits += 1;
    enemy.hp -= effective;
    if (enemy.hp <= 0) {
      enemy.alive = false;
      game.kills += 1;
      game.credits += enemy.bounty;
      destroyed += 1;
    }
  }
  return ["OK FIRE " + hits + " " + destroyed];
}

function handleUpgrade(game, history, tokens) {
  if (tokens.length !== 3) {
    return [err("ARGS")];
  }
  const module = moduleIndex(tokens[1]);
  const delta = parseInteger(tokens[2]);
  if (module < 0) {
    return [err("KIND")];
  }
  if (delta === null) {
    return [err("ARGS")];
  }
  if (!inRange(delta, 1, 5)) {
    return [err("RANGE")];
  }
  const old = [game.weapon, game.shield, game.engine][module];
  if (old + delta > 10) {
    return [err("RANGE")];
  }
  const cost = delta * (20 + 10 * old);
  if (game.credits < cost) {
    return [err("CREDITS")];
  }
  history.record(game);
  game.credits -= cost;
  if (module === 0) {
    game.weapon += delta;
  } else if (module === 1) {
    game.shield += delta;
    game.max_hp += 50 * delta;
    game.hp += 50 * delta;
  } else {
    game.engine += delta;
  }
  return ["OK UPGRADE " + tokens[1] + " " + (old + delta) + " " + cost];
}

module.exports = { handleInit, handleSpawn, handleMove, handleFire, handleUpgrade };
