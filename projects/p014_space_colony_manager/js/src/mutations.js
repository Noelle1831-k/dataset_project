const {
  MAX_STRUCTURES,
  MAX_LEVEL,
  Structure,
  lookup,
} = require("./store");
const { pushSnapshot } = require("./history");
const ranking = require("./ranking");

const BUILD_COST = {
  HAB: [30, 10],
  LAB: [40, 15],
  MINE: [35, 20],
  REACTOR: [45, 25],
  FARM: [25, 10],
};
const UPGRADE_COST = {
  HAB: [20, 8],
  LAB: [25, 10],
  MINE: [20, 12],
  REACTOR: [30, 15],
  FARM: [15, 8],
};

function build(colony, kind, stack) {
  if (colony.structures.length >= MAX_STRUCTURES) {
    return "ERR CAPACITY";
  }
  const [creditCost, alloyCost] = BUILD_COST[kind];
  if (colony.credits < creditCost || colony.alloys < alloyCost) {
    return "ERR FUNDS";
  }
  pushSnapshot(stack, colony);
  colony.credits -= creditCost;
  colony.alloys -= alloyCost;
  const item = new Structure(colony.nextId, kind, 1);
  colony.nextId += 1;
  colony.structures.push(item);
  return `BUILT ${item.id} ${kind} lvl=1 credits=${colony.credits} alloys=${colony.alloys}`;
}

function upgrade(colony, id, stack) {
  const item = lookup(colony, id);
  if (item === null) {
    return "ERR ID";
  }
  if (item.level >= MAX_LEVEL) {
    return "ERR LEVEL";
  }
  let creditCost = UPGRADE_COST[item.kind][0];
  let alloyCost = UPGRADE_COST[item.kind][1];
  creditCost *= item.level;
  alloyCost *= item.level;
  if (colony.credits < creditCost || colony.alloys < alloyCost) {
    return "ERR FUNDS";
  }
  pushSnapshot(stack, colony);
  colony.credits -= creditCost;
  colony.alloys -= alloyCost;
  item.level += 1;
  return `UPGRADED ${id} ${item.kind} lvl=${item.level} credits=${colony.credits} alloys=${colony.alloys}`;
}

function demolish(colony, id, stack) {
  const item = lookup(colony, id);
  if (item === null) {
    return "ERR ID";
  }
  pushSnapshot(stack, colony);
  const creditSalvage = Math.floor(BUILD_COST[item.kind][0] / 2);
  const alloySalvage = Math.floor(BUILD_COST[item.kind][1] / 3);
  colony.credits += creditSalvage;
  colony.alloys += alloySalvage;
  const index = colony.structures.indexOf(item);
  colony.structures.splice(index, 1);
  const capacity = colony.capacity();
  if (colony.pop > capacity) {
    colony.pop = capacity;
  }
  return `REMOVED ${id} ${item.kind} salvage=${creditSalvage}c/${alloySalvage}a credits=${colony.credits} alloys=${colony.alloys} capacity=${capacity}`;
}

function simulateTick(colony) {
  const upkeep = colony.totalLevels();
  const gains = { alloys: 0, energy: 0, science: 0, food: 0 };
  for (const item of colony.structures) {
    const output = ranking.structureOutput(colony, item);
    if (item.kind === "MINE") {
      gains.alloys += output;
    } else if (item.kind === "REACTOR") {
      gains.energy += output;
    } else if (item.kind === "LAB") {
      gains.science += output;
    } else if (item.kind === "FARM") {
      gains.food += output;
    }
  }
  const shortage = colony.energy + gains.energy < upkeep;
  const divisor = shortage ? 2 : 1;
  colony.alloys += Math.floor(gains.alloys / divisor);
  colony.science += Math.floor(gains.science / divisor);
  colony.food += Math.floor(gains.food / divisor);
  colony.credits += Math.floor(colony.pop / 2) + 1;
  colony.turn += 1;
  if (shortage) {
    colony.energy = 0;
  } else {
    colony.energy += gains.energy - upkeep;
  }
  if (colony.food >= colony.pop) {
    colony.food -= colony.pop;
    if (colony.turn % 2 === 0 && colony.pop < colony.capacity()) {
      colony.pop += 1;
    }
  } else {
    colony.food = 0;
    if (colony.pop > 1) {
      colony.pop -= 1;
    }
  }
  return shortage;
}

function advance(colony, ticks, stack) {
  pushSnapshot(stack, colony);
  let shortages = 0;
  for (let i = 0; i < ticks; i += 1) {
    if (simulateTick(colony)) {
      shortages += 1;
    }
  }
  return `STEP turn=${colony.turn} credits=${colony.credits} alloys=${colony.alloys} energy=${colony.energy} science=${colony.science} food=${colony.food} pop=${colony.pop}/${colony.capacity()} shortages=${shortages}`;
}

module.exports = { BUILD_COST, UPGRADE_COST, build, upgrade, demolish, advance };
