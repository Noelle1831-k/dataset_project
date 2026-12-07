"use strict";

function costPer1000(vehicle) {
  let denominator = vehicle.odometer;
  if (denominator < 1) {
    denominator = 1;
  }
  return Math.floor((vehicle.totalCost * 1000) / denominator);
}

function compareRank(left, right) {
  if (left.totalCost !== right.totalCost) {
    return right.totalCost - left.totalCost;
  }
  if (left.serviceCount !== right.serviceCount) {
    return right.serviceCount - left.serviceCount;
  }
  if (left.vid < right.vid) {
    return -1;
  }
  if (left.vid > right.vid) {
    return 1;
  }
  return 0;
}

function rankedVehicles(store, top) {
  const vehicles = store.allVehicles();
  vehicles.sort(compareRank);
  if (vehicles.length > top) {
    return vehicles.slice(0, top);
  }
  return vehicles;
}

function rankRow(rank, vehicle) {
  return [rank, vehicle.vid, costPer1000(vehicle), vehicle.totalCost,
    vehicle.serviceCount];
}

function rankedRows(store, top) {
  const vehicles = rankedVehicles(store, top);
  const rows = [];
  let index = 0;
  for (const vehicle of vehicles) {
    index += 1;
    rows.push(rankRow(index, vehicle));
  }
  return rows;
}

module.exports = { costPer1000, compareRank, rankedVehicles, rankRow,
  rankedRows };
