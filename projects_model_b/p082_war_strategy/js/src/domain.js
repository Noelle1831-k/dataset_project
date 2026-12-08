"use strict";

const { ProtocolError, BAD_ARG, optionalInt, textArg } = require("./lexer");

const TERRAINS = {
  plains: { defenseBp: 10000, trainCost: 5 },
  hills: { defenseBp: 12500, trainCost: 7 },
  forest: { defenseBp: 11500, trainCost: 6 },
  coast: { defenseBp: 10500, trainCost: 6 },
};
const MAX_GOLD = 100000000;
const REGISTER_KEYS = [
  "id", "owner", "terrain", "income", "troops", "defense", "fort",
  "develop", "gold",
];

function buildTerritory(args) {
  for (const key of Object.keys(args)) {
    if (REGISTER_KEYS.indexOf(key) < 0) {
      throw new ProtocolError(BAD_ARG, "unknown " + key);
    }
  }
  const tid = textArg(args, "id");
  const owner = textArg(args, "owner");
  if (!Object.prototype.hasOwnProperty.call(args, "terrain")
      || !Object.prototype.hasOwnProperty.call(TERRAINS, args.terrain)) {
    throw new ProtocolError(BAD_ARG, "terrain");
  }
  return {
    tid,
    owner,
    terrain: args.terrain,
    income: optionalInt(args, "income", 100, 0, 10000),
    troops: optionalInt(args, "troops", 100, 0, 1000000),
    defense: optionalInt(args, "defense", 50, 0, 1000000),
    fort: optionalInt(args, "fort", 0, 0, 5),
    develop: optionalInt(args, "develop", 0, 0, 5),
    gold: optionalInt(args, "gold", 1000, 0, MAX_GOLD),
  };
}

function cloneTerritory(territory) {
  return {
    tid: territory.tid,
    owner: territory.owner,
    terrain: territory.terrain,
    income: territory.income,
    troops: territory.troops,
    defense: territory.defense,
    fort: territory.fort,
    develop: territory.develop,
    gold: territory.gold,
  };
}

function defenseBp(terrain) {
  return TERRAINS[terrain].defenseBp;
}

function trainCost(terrain) {
  return TERRAINS[terrain].trainCost;
}

function combatDefense(territory) {
  return territory.defense + territory.troops * 100
    + territory.fort * 2000 + territory.develop * 500;
}

module.exports = {
  TERRAINS,
  MAX_GOLD,
  buildTerritory,
  cloneTerritory,
  defenseBp,
  trainCost,
  combatDefense,
};
