"use strict";

const domain = require("./domain");

function evaluateMetrics(registry) {
  function summary(state) {
    const score = domain.prosperity(state, registry.items());
    return "SUMMARY tick=" + state.tick + " buildings=" + registry.count()
      + " gold=" + state.gold + " mana=" + state.mana + " wood=" + state.wood
      + " pop=" + state.population + " happy=" + state.happiness
      + " prosperity=" + score;
  }

  function inspect(building) {
    const upkeep = domain.buildingUpkeep(building);
    return "BUILDING id=" + building.id + " type=" + building.type + " tier="
      + building.tier + " x=" + building.x + " y=" + building.y + " value="
      + domain.buildingValue(building) + " upkeep_gold=" + upkeep[0]
      + " upkeep_mana=" + upkeep[1] + " invested_gold=" + building.investedGold;
  }

  function listRow(position, building) {
    return "ROW rank=" + position + " id=" + building.id + " type=" + building.type
      + " tier=" + building.tier + " value=" + domain.buildingValue(building)
      + " x=" + building.x + " y=" + building.y;
  }

  function rankRow(position, building) {
    return "RANK pos=" + position + " id=" + building.id + " value="
      + domain.buildingValue(building) + " tier=" + building.tier + " type="
      + building.type;
  }

  function statistics(items) {
    const values = items.map((item) => domain.buildingValue(item));
    values.sort((left, right) => left - right);
    const count = values.length;
    if (count === 0) {
      return "STATS n=0 total=0 mean_x100=0 median=0 p90=0 min=0 max=0";
    }
    const total = values.reduce((accumulator, value) => accumulator + value, 0);
    const meanX100 = Math.floor(total * 100 / count);
    let median = values[Math.floor(count / 2)];
    if (count % 2 === 0) {
      median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
    }
    const p90 = values[Math.floor((count - 1) * 90 / 100)];
    return "STATS n=" + count + " total=" + total + " mean_x100=" + meanX100
      + " median=" + median + " p90=" + p90 + " min=" + values[0] + " max="
      + values[count - 1];
  }

  return { summary, inspect, listRow, rankRow, statistics };
}

module.exports = { evaluateMetrics };
