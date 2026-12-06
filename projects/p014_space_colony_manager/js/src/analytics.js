const query = require("./query");
const ranking = require("./ranking");

function totalsFor(colony, items) {
  const totals = { alloys: 0, energy: 0, science: 0, food: 0, upkeep: 0 };
  for (const item of items) {
    const output = ranking.structureOutput(colony, item);
    if (item.kind === "MINE") {
      totals.alloys += output;
    } else if (item.kind === "REACTOR") {
      totals.energy += output;
    } else if (item.kind === "LAB") {
      totals.science += output;
    } else if (item.kind === "FARM") {
      totals.food += output;
    }
    totals.upkeep += item.level;
  }
  return totals;
}

function renderReport(colony, kind = null) {
  const selected = kind === null || kind === "ALL" ? null : kind;
  const visible = ranking.rankStructures(colony, selected);
  const counts = query.typeCounts(colony);
  const [low, high] = query.levelExtremes(visible);
  const levelSum = query.levelTotal(visible);
  const totalLevels = colony.totalLevels();
  const average = visible.length > 0 ? Math.floor(levelSum / visible.length) : 0;
  const totals = totalsFor(colony, visible);
  const lines = [
    `COLONY ${colony.planet} TURN ${colony.turn}`,
    `RES credits=${colony.credits} alloys=${colony.alloys} energy=${colony.energy} science=${colony.science} food=${colony.food} pop=${colony.pop}/${colony.capacity()}`,
    `STRUCTS total=${colony.structures.length} shown=${visible.length}`,
    `TYPES hab=${counts.HAB} lab=${counts.LAB} mine=${counts.MINE} reactor=${counts.REACTOR} farm=${counts.FARM}`,
    `TOTAL prod_alloys=${totals.alloys} prod_energy=${totals.energy} prod_science=${totals.science} prod_food=${totals.food} upkeep=${totals.upkeep}`,
    `STAT avg_level=${average} min_level=${low} max_level=${high} top_id=${visible.length > 0 ? visible[0].id : 0} total_levels=${totalLevels}`,
    "LIST",
  ];
  for (const item of visible) {
    lines.push(`S ${item.id} ${item.kind} ${item.level} ${ranking.structureOutput(colony, item)}`);
  }
  lines.push("END");
  return lines.join("\n");
}

module.exports = { totalsFor, renderReport };
