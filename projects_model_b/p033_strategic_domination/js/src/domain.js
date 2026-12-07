"use strict";
const TERRAINS = ["plain", "forest", "hill", "fort"];
const TERRAIN_BONUS = { plain: 0, forest: 40, hill: 90, fort: 160 };
const MAX_TERRITORIES = 96;
const MAX_HISTORY = 64;
const MAX_TROOPS = 9999;
const MAX_SUPPLY = 9999;
const MAX_INTEL = 999;
const Status = Object.freeze({ ROUTED: "routed", STRAINED: "strained", READY: "ready" });
function createTerritory(tid, faction, terrain, troops, supply, intel = 0) {
  return { tid, faction, terrain, troops, supply, intel };
}
function cloneTerritory(item) {
  return createTerritory(item.tid, item.faction, item.terrain, item.troops, item.supply, item.intel);
}
function scoreOf(item) {
  return item.troops * 5 + item.supply * 3 + item.intel * 2 + TERRAIN_BONUS[item.terrain];
}
function statusOf(item) {
  if (item.troops === 0) return Status.ROUTED;
  if (item.supply < 200) return Status.STRAINED;
  return Status.READY;
}
module.exports = { TERRAINS, TERRAIN_BONUS, MAX_TERRITORIES, MAX_HISTORY, MAX_TROOPS,
  MAX_SUPPLY, MAX_INTEL, Status, createTerritory, cloneTerritory, scoreOf, statusOf };
