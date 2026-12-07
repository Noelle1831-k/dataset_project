'use strict';

function filterMissions(missions, body) {
  if (body === null || body === undefined) return missions.slice();
  return missions.filter((mission) => mission.at === body);
}

function primaryValue(mission, sortKey) {
  if (sortKey === 'FUEL') return mission.fuel;
  if (sortKey === 'HULL') return mission.hull;
  return mission.science;
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function rankMissions(missions, sortKey, descending, top) {
  const ordered = missions.slice().sort((left, right) => {
    if (sortKey === 'ID') {
      const idOrder = compareText(left.mid, right.mid);
      return descending ? -idOrder : idOrder;
    }
    const delta = primaryValue(left, sortKey) - primaryValue(right, sortKey);
    if (delta !== 0) return descending ? -delta : delta;
    return compareText(left.mid, right.mid);
  });
  return ordered.slice(0, top);
}

module.exports = { filterMissions, rankMissions };
