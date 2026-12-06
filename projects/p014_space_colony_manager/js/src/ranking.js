const query = require("./query");

const BASE_OUTPUT = { HAB: 0, LAB: 2, MINE: 2, REACTOR: 3, FARM: 3 };
const PLANET_BONUS = {
  "MARS:MINE": 2,
  "EUROPA:LAB": 2,
  "TITAN:REACTOR": 2,
};

function structureOutput(colony, item) {
  const base = BASE_OUTPUT[item.kind];
  const bonus = PLANET_BONUS[`${colony.planet}:${item.kind}`] || 0;
  return (base + bonus) * item.level;
}

function rankStructures(colony, kind = null) {
  const items = query.filterStructures(colony, kind);
  items.sort((left, right) => {
    if (right.level !== left.level) {
      return right.level - left.level;
    }
    const rightOutput = structureOutput(colony, right);
    const leftOutput = structureOutput(colony, left);
    if (rightOutput !== leftOutput) {
      return rightOutput - leftOutput;
    }
    return left.id - right.id;
  });
  return items;
}

function topIdentifier(colony, kind = null) {
  const ranked = rankStructures(colony, kind);
  return ranked.length > 0 ? ranked[0].id : 0;
}

module.exports = {
  BASE_OUTPUT,
  PLANET_BONUS,
  structureOutput,
  rankStructures,
  topIdentifier,
};
