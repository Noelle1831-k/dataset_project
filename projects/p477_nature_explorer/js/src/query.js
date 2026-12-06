"use strict";

const { isHabitat, isKind, parseInteger } = require("./parser");

function cmdList(store, args) {
  if (args.length < 2 || args.length > 3) {
    console.log("ERR ARG");
    return;
  }
  const kindFilter = args[0];
  const habitatFilter = args[1];
  if (kindFilter !== "ALL" && !isKind(kindFilter)) {
    console.log("ERR DOMAIN");
    return;
  }
  if (habitatFilter !== "ALL" && !isHabitat(habitatFilter)) {
    console.log("ERR DOMAIN");
    return;
  }
  let threshold = 0;
  if (args.length === 3) {
    threshold = parseInteger(args[2]);
    if (threshold === null) {
      console.log("ERR ARG");
      return;
    }
    if (threshold < 0 || threshold > 100) {
      console.log("ERR DOMAIN");
      return;
    }
  }
  let emitted = 0;
  for (const entity of store.items) {
    if (kindFilter !== "ALL" && entity.kind !== kindFilter) {
      continue;
    }
    if (habitatFilter !== "ALL" && entity.habitat !== habitatFilter) {
      continue;
    }
    if (entity.rarity < threshold) {
      continue;
    }
    console.log(entity.id + "|" + entity.kind + "|" + entity.habitat + "|" +
      entity.rarity + "|" + entity.count + "|" + entity.name);
    emitted += 1;
  }
  console.log("END " + emitted);
}

module.exports = { cmdList };
