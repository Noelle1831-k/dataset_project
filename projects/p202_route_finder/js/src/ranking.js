const { matchesFilters } = require("./query");

function score(road) {
  return road.quality * 100 + (10 - road.traffic) * 50;
}

function compareRanked(left, right) {
  const scoreDelta = score(right) - score(left);
  if (scoreDelta !== 0) {
    return scoreDelta;
  }
  if (left.distance !== right.distance) {
    return left.distance - right.distance;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function selectCandidates(store, minQuality, maxTraffic) {
  const selected = [];
  for (const road of store.all()) {
    if (matchesFilters(road, minQuality, maxTraffic)) {
      selected.push(road);
    }
  }
  return selected;
}

function rankRoads(store, limit, minQuality, maxTraffic) {
  const candidates = selectCandidates(store, minQuality, maxTraffic);
  if (candidates.length === 0) {
    return [];
  }
  candidates.sort(compareRanked);
  const ranked = [];
  for (let index = 0; index < candidates.length && index < limit; index += 1) {
    const road = candidates[index];
    ranked.push({ position: index + 1, road, score: score(road) });
  }
  return ranked;
}

module.exports = { score, rankRoads };
