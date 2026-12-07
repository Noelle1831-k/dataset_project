"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const query = require("./query");

function cmdInit(state, hist, args) {
  if (!parser.arityOk(args, 1)) {
    return ["ERR SYNTAX"];
  }
  const size = parser.intArg(args, 0);
  if (size === null) {
    return ["ERR INT"];
  }
  if (size < 1 || size > parser.MAX_CHAMBERS) {
    return ["ERR RANGE"];
  }
  if (state.inited) {
    return ["ERR STATE"];
  }
  store.initMaze(state, size);
  return ["INIT " + size + " hero=1"];
}

function cmdSpawn(state, hist, args) {
  if (!parser.arityOk(args, 4)) {
    return ["ERR SYNTAX"];
  }
  const heroId = parser.intArg(args, 0);
  const atk = parser.intArg(args, 1);
  const defense = parser.intArg(args, 2);
  const hp = parser.intArg(args, 3);
  if (heroId === null || atk === null || defense === null || hp === null) {
    return ["ERR INT"];
  }
  if (heroId < 1 || heroId > parser.MAX_HEROES) {
    return ["ERR RANGE"];
  }
  if (atk < 1 || atk > 50 || defense < 0 || defense > 50 || hp < 1 || hp > 200) {
    return ["ERR RANGE"];
  }
  if (store.findHero(state, heroId) !== null) {
    return ["ERR HERO_EXISTS"];
  }
  history.pushHistory(hist, state);
  store.addHero(state, heroId, atk, defense, hp);
  return ["SPAWN " + heroId + " hp=" + hp];
}

function cmdMove(state, hist, args) {
  if (!parser.arityOk(args, 2)) {
    return ["ERR SYNTAX"];
  }
  const heroId = parser.intArg(args, 0);
  const delta = parser.intArg(args, 1);
  if (heroId === null || delta === null) {
    return ["ERR INT"];
  }
  if (delta === 0 || delta < -63 || delta > 63) {
    return ["ERR RANGE"];
  }
  const hero = store.findHero(state, heroId);
  if (hero === null) {
    return ["ERR NO_HERO"];
  }
  if (!hero.alive) {
    return ["ERR DEAD"];
  }
  history.pushHistory(hist, state);
  const direction = delta > 0 ? 1 : -1;
  const steps = delta > 0 ? delta : -delta;
  let walked = 0;
  while (walked < steps) {
    const nxt = store.clampPosition(state, hero.pos + direction);
    if (nxt === hero.pos) {
      break;
    }
    hero.pos = nxt;
    state.moves += 1;
    walked += 1;
    if (state.cleared[nxt - 1]) {
      continue;
    }
    const dmg = query.trapDamage(state, nxt, hero.def);
    hero.hp -= dmg;
    if (hero.hp <= 0) {
      hero.hp = 0;
      hero.alive = 0;
      break;
    }
  }
  return ["MOVE " + heroId + " " + hero.pos + " hp=" + hero.hp + " alive=" + hero.alive];
}

function cmdFight(state, hist, args) {
  if (!parser.arityOk(args, 1)) {
    return ["ERR SYNTAX"];
  }
  const heroId = parser.intArg(args, 0);
  if (heroId === null) {
    return ["ERR INT"];
  }
  const hero = store.findHero(state, heroId);
  if (hero === null) {
    return ["ERR NO_HERO"];
  }
  if (!hero.alive) {
    return ["ERR DEAD"];
  }
  const idx = query.chamberAt(state, hero.pos);
  if (idx < 0) {
    return ["ERR RANGE"];
  }
  if (state.cleared[idx]) {
    return ["ERR ALREADY_CLEARED"];
  }
  history.pushHistory(hist, state);
  const danger = state.danger[idx];
  const loot = state.loot[idx];
  let hit = hero.atk - Math.floor(danger / 2);
  if (hit < 1) {
    hit = 1;
  }
  const rounds = Math.floor((danger * 2 + hit - 1) / hit);
  let perRound = Math.floor((danger + 1) / 2) - Math.floor(hero.def / 4);
  if (perRound < 1) {
    perRound = 1;
  }
  const taken = (rounds - 1) * perRound;
  if (taken >= hero.hp) {
    hero.hp = 0;
    hero.alive = 0;
    return ["FIGHT " + heroId + " dead=1 pos=" + hero.pos + " rounds=" + rounds];
  }
  hero.hp -= taken;
  state.cleared[idx] = 1;
  hero.score += loot * 10 + danger * 3;
  state.lootTotal += loot;
  const item = state.chamberItem[idx];
  hero.bag[item] += 1;
  return ["FIGHT " + heroId + " cleared=" + hero.pos + " hp=" + hero.hp +
    " score=" + hero.score + " item=" + parser.itemName(item) + " rounds=" + rounds];
}

function cmdUse(state, hist, args) {
  if (!parser.arityOk(args, 2)) {
    return ["ERR SYNTAX"];
  }
  const heroId = parser.intArg(args, 0);
  if (heroId === null) {
    return ["ERR INT"];
  }
  const slot = parser.itemIndex(args[1]);
  if (slot === null) {
    return ["ERR SYNTAX"];
  }
  const hero = store.findHero(state, heroId);
  if (hero === null) {
    return ["ERR NO_HERO"];
  }
  if (!hero.alive) {
    return ["ERR DEAD"];
  }
  if (hero.bag[slot] < 1) {
    return ["ERR NO_ITEM"];
  }
  history.pushHistory(hist, state);
  hero.bag[slot] -= 1;
  if (slot === 0) {
    hero.hp = Math.min(hero.maxhp, hero.hp + 20);
  } else if (slot === 1) {
    hero.atk = Math.min(99, hero.atk + 2);
  } else {
    hero.def = Math.min(50, hero.def + 2);
  }
  return ["USE " + heroId + " " + parser.itemName(slot) + " hp=" + hero.hp +
    " atk=" + hero.atk + " def=" + hero.def + " left=" + hero.bag[slot]];
}

module.exports = { cmdInit, cmdSpawn, cmdMove, cmdFight, cmdUse };
