"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

const ZONE_TICK_DAMAGE = 5;
const ZONE_SHRINK_DAMAGE = 7;

function doSpawn(a, args) {
  if (args.length !== 5) {
    return parser.badArgs();
  }
  const pid = parser.parseId(args[0]);
  const x = parser.parseIntStrict(args[1]);
  const y = parser.parseIntStrict(args[2]);
  const hp = parser.parseIntStrict(args[3]);
  const squad = parser.parseId(args[4]);
  if (pid === null || squad === null) {
    return parser.badArgs();
  }
  if (x === null || y === null || hp === null) {
    return parser.badArgs();
  }
  if (!store.hasArena(a)) {
    return parser.err("NO_INIT");
  }
  if (store.hasPlayer(a, pid)) {
    return parser.err("DUP_ID");
  }
  if (!store.inBounds(a, x, y)) {
    return parser.err("RANGE");
  }
  if (hp < 1 || hp > 100) {
    return parser.err("RANGE");
  }
  history.record(a);
  a.players[pid] = store.newPlayer(pid, x, y, hp, squad);
  return "OK SPAWN " + pid;
}

function doLoot(a, args) {
  if (args.length !== 3) {
    return parser.badArgs();
  }
  const pid = parser.parseId(args[0]);
  const kind = args[1].toLowerCase();
  const tier = parser.parseIntStrict(args[2]);
  if (pid === null || tier === null) {
    return parser.badArgs();
  }
  if (kind !== "weapon" && kind !== "vest") {
    return parser.badArgs();
  }
  const limit = kind === "weapon" ? 3 : 2;
  if (tier < 0 || tier > limit) {
    return parser.err("RANGE");
  }
  if (!store.hasArena(a)) {
    return parser.err("NO_INIT");
  }
  const p = store.getPlayer(a, pid);
  if (p === null) {
    return parser.err("NO_PLAYER");
  }
  const cur = p[kind];
  if (tier <= cur) {
    return "OK LOOT " + pid + " " + String(cur);
  }
  history.record(a);
  p[kind] = tier;
  return "OK LOOT " + pid + " " + String(tier);
}

function doMove(a, args) {
  if (args.length !== 3) {
    return parser.badArgs();
  }
  const pid = parser.parseId(args[0]);
  const dx = parser.parseIntStrict(args[1]);
  const dy = parser.parseIntStrict(args[2]);
  if (pid === null || dx === null || dy === null) {
    return parser.badArgs();
  }
  if (!store.hasArena(a)) {
    return parser.err("NO_INIT");
  }
  const p = store.getPlayer(a, pid);
  if (p === null) {
    return parser.err("NO_PLAYER");
  }
  history.record(a);
  const top = a.n - 1;
  p.x = store.clamp(p.x + dx, 0, top);
  p.y = store.clamp(p.y + dy, 0, top);
  if (!store.inZone(a, p.x, p.y)) {
    p.hp -= ZONE_TICK_DAMAGE;
    if (p.hp < 0) {
      p.hp = 0;
    }
  }
  if (p.hp === 0) {
    store.removePlayer(a, pid);
    return "OK MOVE " + pid + " " + String(p.x) + " " + String(p.y) + " 0";
  }
  return "OK MOVE " + pid + " " + String(p.x) + " " + String(p.y) + " " + String(p.hp);
}

function doZone(a, args) {
  if (args.length !== 0) {
    return parser.badArgs();
  }
  if (!store.hasArena(a)) {
    return parser.err("NO_INIT");
  }
  history.record(a);
  let nw = Math.floor(a.zw / 2);
  if (nw < 2) {
    nw = 2;
  }
  let nh = Math.floor(a.zh / 2);
  if (nh < 2) {
    nh = 2;
  }
  a.zw = nw;
  a.zh = nh;
  store.zoneDamage(a, ZONE_SHRINK_DAMAGE);
  return "OK ZONE " + String(nw) + " " + String(nh) + " " + String(store.countAlive(a));
}

function doAttack(a, args) {
  if (args.length !== 2) {
    return parser.badArgs();
  }
  const aid = parser.parseId(args[0]);
  const tid = parser.parseId(args[1]);
  if (aid === null || tid === null) {
    return parser.badArgs();
  }
  if (!store.hasArena(a)) {
    return parser.err("NO_INIT");
  }
  if (aid === tid) {
    return parser.err("SELF");
  }
  const att = store.getPlayer(a, aid);
  const tgt = store.getPlayer(a, tid);
  if (att === null || tgt === null) {
    return parser.err("NO_PLAYER");
  }
  if (store.chebyshev(att, tgt) > 1) {
    return parser.err("RANGE");
  }
  history.record(a);
  let dmg = 8 + 3 * att.weapon - 2 * tgt.vest;
  if (dmg < 1) {
    dmg = 1;
  }
  tgt.hp -= dmg;
  if (tgt.hp < 0) {
    tgt.hp = 0;
  }
  if (tgt.hp === 0) {
    att.kills += 1;
    a.kills += 1;
    store.removePlayer(a, tid);
  }
  const alive = store.countAlive(a);
  return "OK ATTACK " + aid + " " + tid + " " + String(dmg) + " " +
    String(tgt.hp) + " " + String(alive);
}

function doSquad(a, args) {
  if (args.length !== 2) {
    return parser.badArgs();
  }
  const pid = parser.parseId(args[0]);
  const name = parser.parseId(args[1]);
  if (pid === null || name === null) {
    return parser.badArgs();
  }
  if (!store.hasArena(a)) {
    return parser.err("NO_INIT");
  }
  const p = store.getPlayer(a, pid);
  if (p === null) {
    return parser.err("NO_PLAYER");
  }
  history.record(a);
  p.squad = name;
  return "OK SQUAD " + pid + " " + name;
}

module.exports = { doSpawn, doLoot, doMove, doZone, doAttack, doSquad };
