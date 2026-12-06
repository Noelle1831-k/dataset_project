"use strict";

const { isHabitat, parseInteger } = require("./parser");

function scoreOf(entity) {
  return entity.rarity * 100 + entity.count;
}

function compareRank(left, right) {
  const leftScore = scoreOf(left);
  const rightScore = scoreOf(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return left.id - right.id;
}

function cmdRank(store, args) {
  if (args.length !== 2) {
    console.log("ERR ARG");
    return;
  }
  const limit = parseInteger(args[0]);
  if (limit === null) {
    console.log("ERR ARG");
    return;
  }
  if (limit < 1 || limit > 10000) {
    console.log("ERR DOMAIN");
    return;
  }
  const habitat = args[1];
  if (habitat !== "ALL" && !isHabitat(habitat)) {
    console.log("ERR DOMAIN");
    return;
  }
  const pool = [];
  for (const entity of store.items) {
    if (habitat === "ALL" || entity.habitat === habitat) {
      pool.push(entity);
    }
  }
  pool.sort(compareRank);
  const emitted = Math.min(limit, pool.length);
  for (let pos = 0; pos < emitted; pos += 1) {
    const entity = pool[pos];
    console.log((pos + 1) + "|" + entity.id + "|" + entity.kind + "|" +
      entity.habitat + "|" + entity.rarity + "|" + entity.count + "|" +
      entity.name + "|" + scoreOf(entity));
  }
  console.log("END " + emitted);
}

module.exports = { scoreOf, compareRank, cmdRank };
