const TYPES = ["HAB", "LAB", "MINE", "REACTOR", "FARM"];

function filterStructures(colony, kind = null) {
  if (kind === null || kind === "ALL") {
    return colony.structures.slice();
  }
  return colony.structures.filter((item) => item.kind === kind);
}

function typeCounts(colony) {
  const counts = {};
  for (const kind of TYPES) {
    counts[kind] = 0;
  }
  for (const item of colony.structures) {
    counts[item.kind] += 1;
  }
  return counts;
}

function levelExtremes(items) {
  if (items.length === 0) {
    return [0, 0];
  }
  let low = items[0].level;
  let high = items[0].level;
  for (const item of items) {
    if (item.level < low) {
      low = item.level;
    }
    if (item.level > high) {
      high = item.level;
    }
  }
  return [low, high];
}

function levelTotal(items) {
  let total = 0;
  for (const item of items) {
    total += item.level;
  }
  return total;
}

module.exports = {
  TYPES,
  filterStructures,
  typeCounts,
  levelExtremes,
  levelTotal,
};
