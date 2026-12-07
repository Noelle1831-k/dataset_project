"use strict";

const { buildingScore } = require("./domain");
const { filterBuildings, rankBuildings } = require("./search");

function computeStats(registry) {
  const levels = Object.values(registry.state.buildings)
    .map((item) => item.level)
    .sort((left, right) => left - right);
  const count = levels.length;
  const totalLevels = levels.reduce((total, level) => total + level, 0);
  const meanLevel = count ? Math.floor(totalLevels / count) : 0;
  let medianLevel = 0;
  let p90Level = 0;
  if (count === 1 || count % 2 === 1) {
    medianLevel = count ? levels[Math.floor(count / 2)] : 0;
  } else if (count > 0) {
    medianLevel = Math.floor((levels[count / 2 - 1] + levels[count / 2]) / 2);
  }
  if (count) {
    const rank = Math.floor((9 * count + 9) / 10);
    p90Level = levels[Math.max(0, rank - 1)];
  }
  const construction = Object.values(registry.state.buildings)
    .reduce((total, item) => total + buildingScore(item), 0);
  const score = Math.floor(registry.state.gold / 10) + Math.floor(registry.state.food / 20)
    + registry.state.army * 2 + construction;
  const power = registry.state.army + registry.barracksCount() * 20 + totalLevels * 5;
  return {
    count, mean: meanLevel, median: medianLevel, p90: p90Level,
    high: levels.filter((level) => level >= 3).length, score, power,
  };
}

function renderState(registry) {
  const state = registry.state;
  return `STATE turn=${state.turn} gold=${state.gold} food=${state.food} army=${state.army} buildings=${registry.count()} raids=${state.raids} wins=${state.wins} losses=${state.losses} alert=${state.alerts}`;
}

function renderStats(registry) {
  const stats = computeStats(registry);
  return `STATS score=${stats.score} buildings=${stats.count} farms=${registry.typeCount("farm")} mines=${registry.typeCount("mine")} barracks=${registry.barracksCount()} power=${stats.power} mean_level=${stats.mean} median_level=${stats.median} p90_level=${stats.p90} high_level=${stats.high} raids=${registry.state.raids} wins=${registry.state.wins} losses=${registry.state.losses} alert=${registry.state.alerts}`;
}

function renderFilter(registry, kind = undefined, minLevel = 1) {
  const matches = filterBuildings(registry, kind, minLevel);
  const lines = [`FILTER count=${matches.length}`];
  for (const item of matches) {
    lines.push(`ITEM id=${item.id} type=${item.type} level=${item.level} score=${buildingScore(item)}`);
  }
  return lines;
}

function renderRank(registry, top = 3) {
  const items = rankBuildings(registry, top);
  if (items.length === 0) return ["RANK none"];
  const lines = [];
  items.forEach((item, index) => {
    lines.push(`RANK rank=${index + 1} id=${item.id} type=${item.type} level=${item.level} score=${buildingScore(item)}`);
  });
  return lines;
}

module.exports = { computeStats, renderState, renderStats, renderFilter, renderRank };
