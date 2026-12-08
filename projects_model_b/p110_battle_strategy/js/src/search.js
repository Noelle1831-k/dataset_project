'use strict';

function matches(unit, side, zone, uid) {
  if (!unit.active) {
    return false;
  }
  if (side !== undefined && unit.side !== side) {
    return false;
  }
  if (zone !== undefined && unit.zone !== zone) {
    return false;
  }
  if (uid !== undefined && unit.uid !== uid) {
    return false;
  }
  return true;
}

function filterUnits(units, side, zone, uid) {
  const kept = [];
  units.forEach((unit) => {
    if (matches(unit, side, zone, uid)) {
      kept.push(unit);
    }
  });
  return kept;
}

function compareUnits(left, right) {
  if (left.str !== right.str) {
    return right.str - left.str;
  }
  if (left.morale !== right.morale) {
    return right.morale - left.morale;
  }
  return left.seq - right.seq;
}

function sortUnits(units) {
  const ordered = units.slice();
  ordered.sort(compareUnits);
  return ordered;
}

function topK(units, limit) {
  if (limit === undefined) {
    return units.slice();
  }
  if (limit <= 0) {
    return [];
  }
  return units.slice(0, limit);
}

function strongest(units) {
  let best;
  for (let i = 0; i < units.length; i += 1) {
    const unit = units[i];
    if (!unit.active) {
      continue;
    }
    if (best === undefined || compareUnits(unit, best) < 0) {
      best = unit;
    }
  }
  return best;
}

function zoneScan(units, zones) {
  const buckets = {};
  for (let zone = 1; zone <= zones; zone += 1) {
    buckets[zone] = [];
  }
  units.forEach((unit) => {
    if (unit.active && buckets[unit.zone] !== undefined) {
      buckets[unit.zone].push(unit);
    }
  });
  return buckets;
}

module.exports = { matches, filterUnits, compareUnits, sortUnits, topK, strongest, zoneScan };
