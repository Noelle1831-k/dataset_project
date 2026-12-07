"use strict";

// State transitions: INIT, SPAWN and SHOT with invariant checks.

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

const HIT_THRESHOLD = 55;
const KILL_BONUS = 100;

function cmdInit(game, toks) {
  if (game.ready) {
    return ["ERR ALREADY_INIT"];
  }
  if (!parser.needArgc(toks, 4)) {
    return ["ERR BAD_ARGS"];
  }
  const name = parser.parseName(toks[1]);
  if (name === null) {
    return ["ERR BAD_ARGS"];
  }
  const capacity = parser.parseIntStrict(toks[2]);
  if (!parser.inRange(capacity, 1, store.MAX_CAP)) {
    return ["ERR RANGE"];
  }
  const xp = parser.parseIntStrict(toks[3]);
  if (!parser.inRange(xp, 0, 100000)) {
    return ["ERR RANGE"];
  }
  game.ready = true;
  game.mission = name;
  game.capacity = capacity;
  game.baseXp = xp;
  return ["OK INIT " + name + " cap=" + capacity + " xp=" + xp];
}

function cmdSpawn(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!parser.needArgc(toks, 6)) {
    return ["ERR BAD_ARGS"];
  }
  const id = parser.parseIntStrict(toks[1]);
  if (!parser.inRange(id, 1, store.MAX_TARGETS)) {
    return ["ERR BAD_ID"];
  }
  const name = parser.parseName(toks[2]);
  if (name === null) {
    return ["ERR BAD_ARGS"];
  }
  const dist = parser.parseIntStrict(toks[3]);
  if (!parser.inRange(dist, 1, 5000)) {
    return ["ERR RANGE"];
  }
  const priority = parser.parseIntStrict(toks[4]);
  if (!parser.inRange(priority, 1, 5)) {
    return ["ERR RANGE"];
  }
  const hp = parser.parseIntStrict(toks[5]);
  if (!parser.inRange(hp, 1, 500)) {
    return ["ERR RANGE"];
  }
  if (game.find(id) !== null) {
    return ["ERR DUP_ID"];
  }
  if (game.isFull()) {
    return ["ERR CAPACITY"];
  }
  game.add(store.makeTarget(id, name, dist, priority, hp));
  history.pushSpawn(game, id);
  return ["OK SPAWN " + id];
}

function shotScore(dist, priority, acc, rng, wind) {
  let rangePen = 0;
  if (dist > rng) {
    rangePen = Math.floor((dist - rng) / 50) * 6;
  }
  const windPen = Math.abs(wind) * 2;
  return acc - rangePen - windPen + priority * 4;
}

function cmdShot(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!parser.needArgc(toks, 4)) {
    return ["ERR BAD_ARGS"];
  }
  const id = parser.parseIntStrict(toks[1]);
  if (!parser.inRange(id, 1, store.MAX_TARGETS)) {
    return ["ERR BAD_ID"];
  }
  const target = game.find(id);
  if (target === null) {
    return ["ERR NO_TARGET"];
  }
  const ridx = store.rifleIndex(toks[2]);
  if (ridx < 0) {
    return ["ERR BAD_RIFLE"];
  }
  const wind = parser.parseIntStrict(toks[3]);
  if (wind === null) {
    return ["ERR BAD_ARGS"];
  }
  if (!parser.inRange(wind, -20, 20)) {
    return ["ERR RANGE"];
  }
  if (target.hp <= 0) {
    return ["ERR DEAD_TARGET"];
  }
  const rifle = store.RIFLES[ridx];
  const hitScore = shotScore(target.dist, target.priority, rifle.acc, rifle.rng, wind);
  history.pushShot(game, target);
  game.shots += 1;
  target.shots += 1;
  if (hitScore < HIT_THRESHOLD) {
    return ["MISS " + id + " score=" + target.score];
  }
  game.hits += 1;
  target.hits += 1;
  const dmg = rifle.dmg + Math.floor(hitScore / 10);
  target.hp -= dmg;
  let killed = false;
  if (target.hp <= 0) {
    target.hp = 0;
    killed = true;
    target.score += hitScore + KILL_BONUS;
    game.score += hitScore + KILL_BONUS;
  } else {
    target.score += hitScore;
    game.score += hitScore;
  }
  if (killed) {
    return ["KILL " + id + " dmg=" + dmg + " score=" + target.score + " bonus=" + KILL_BONUS];
  }
  return ["HIT " + id + " dmg=" + dmg + " hp=" + target.hp + " score=" + target.score];
}

module.exports = { HIT_THRESHOLD, KILL_BONUS, cmdInit, cmdSpawn, shotScore, cmdShot };
