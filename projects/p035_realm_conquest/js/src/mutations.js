const { parseIntStrict, parseTerrain, parseOwner, terrainFactor, validName } = require("./parser");
const { Realm, UNIT_LIMIT } = require("./store");

function initGame(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const count = parseIntStrict(args[0]);
  if (count === null || count < 1 || count > 500) {
    return "ERR ARG";
  }
  store.reset();
  const ownerCycle = [1, 2, 0];
  for (let i = 0; i < count; i += 1) {
    const rid = i + 1;
    const terrain = (i * 2) % 3;
    const owner = ownerCycle[i % 3];
    const troops = 10 + (i * 7) % 16;
    const gold = 20 + (i * 11) % 30;
    const defense = 3 + i % 7;
    store.add(new Realm(rid, "R" + rid, terrain, owner, troops, gold, defense));
  }
  return "OK INIT " + count;
}

function addRealm(store, args) {
  if (!store.active) {
    return "ERR UNINIT";
  }
  if (args.length !== 7) {
    return "ERR ARG";
  }
  const rid = parseIntStrict(args[0]);
  const name = args[1];
  const terrain = parseTerrain(args[2]);
  const owner = parseOwner(args[3]);
  const troops = parseIntStrict(args[4]);
  const gold = parseIntStrict(args[5]);
  const defense = parseIntStrict(args[6]);
  if (rid === null || rid < 1 || rid > 1000000 || !validName(name)) {
    return "ERR ARG";
  }
  if (terrain < 0) {
    return "ERR TERRAIN";
  }
  if (owner < 0) {
    return "ERR OWNER";
  }
  if (troops === null || gold === null || defense === null) {
    return "ERR ARG";
  }
  if (troops < 0 || troops > 1000000 || defense < 0 || defense > 1000000) {
    return "ERR ARG";
  }
  if (gold < 0 || gold > 1000000000) {
    return "ERR ARG";
  }
  if (store.find(rid) !== null) {
    return "ERR DUP";
  }
  if (store.realms.length >= 600) {
    return "ERR ARG";
  }
  store.remember();
  store.add(new Realm(rid, name, terrain, owner, troops, gold, defense));
  store.turn += 1;
  return "OK ADD " + rid;
}

function train(store, args) {
  if (!store.active) {
    return "ERR UNINIT";
  }
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const rid = parseIntStrict(args[0]);
  const units = parseIntStrict(args[1]);
  if (rid === null || units === null || units < 1 || units > UNIT_LIMIT) {
    return "ERR ARG";
  }
  const realm = store.find(rid);
  if (realm === null) {
    return "ERR ID";
  }
  if (realm.owner !== 1) {
    return "ERR OWNER";
  }
  const cost = units * 4;
  if (realm.gold < cost) {
    return "ERR GOLD";
  }
  store.remember();
  realm.gold -= cost;
  realm.troops += units;
  store.turn += 1;
  return "OK TRAIN " + rid + " " + units;
}

function move(store, args) {
  if (!store.active) {
    return "ERR UNINIT";
  }
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const srcId = parseIntStrict(args[0]);
  const dstId = parseIntStrict(args[1]);
  const units = parseIntStrict(args[2]);
  if (srcId === null || dstId === null || units === null) {
    return "ERR ARG";
  }
  if (srcId === dstId || units < 1 || units > UNIT_LIMIT) {
    return "ERR ARG";
  }
  const src = store.find(srcId);
  const dst = store.find(dstId);
  if (src === null || dst === null) {
    return "ERR ID";
  }
  if (src.owner !== 1) {
    return "ERR OWNER";
  }
  if (src.troops < units) {
    return "ERR TROOPS";
  }
  store.remember();
  store.turn += 1;
  src.troops -= units;
  if (dst.owner === src.owner) {
    dst.troops += units;
    return "OK MOVE REINFORCE " + dstId + " " + units;
  }
  const attack = units * 2;
  const defense = dst.troops + dst.defense * terrainFactor(dst.terrain);
  if (attack > defense) {
    let survivors = Math.floor((attack - defense) / 2);
    if (survivors < 1) {
      survivors = 1;
    }
    dst.owner = src.owner;
    dst.troops = survivors;
    if (dst.defense > 0) {
      dst.defense -= 1;
    }
    return "OK MOVE CAPTURE " + dstId + " " + survivors;
  }
  const loss = Math.floor(attack / 2);
  dst.troops -= loss;
  if (dst.troops < 0) {
    dst.troops = 0;
  }
  return "OK MOVE REPEL " + dstId + " " + dst.troops;
}

module.exports = { initGame, addRealm, train, move };
