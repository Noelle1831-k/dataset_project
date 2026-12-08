"use strict";

const CLASS_FILTERS = ["ALL", "RWD", "AWD", "FWD"];

function compareRank(left, right) {
  if (left.total !== right.total) {
    return right.total - left.total;
  }
  if (left.best !== right.best) {
    return right.best - left.best;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankKey(driver) {
  return [-driver.total, -driver.best, driver.id];
}

function filterDrivers(drivers, minTotal, carClass) {
  const rows = [];
  for (const driver of drivers) {
    if (driver.total < minTotal) {
      continue;
    }
    if (carClass !== "ALL" && driver.carClass !== carClass) {
      continue;
    }
    rows.push(driver);
  }
  rows.sort(compareRank);
  const lines = ["FILTER count=" + rows.length];
  for (const driver of rows) {
    lines.push("ROW id=" + driver.id + " total=" + driver.total + " best=" + driver.best +
      " class=" + driver.carClass);
  }
  return lines;
}

function leaderboard(drivers, topK) {
  const rows = drivers.slice().sort(compareRank);
  if (rows.length > topK) {
    rows.length = topK;
  }
  const lines = ["LEADERBOARD count=" + rows.length];
  for (let index = 0; index < rows.length; index += 1) {
    const driver = rows[index];
    lines.push("RANK rank=" + (index + 1) + " id=" + driver.id + " total=" + driver.total +
      " best=" + driver.best);
  }
  return lines;
}

function countBelow(drivers, threshold) {
  let count = 0;
  for (const driver of drivers) {
    if (driver.runs > 0 && driver.total < threshold) {
      count += 1;
    }
  }
  return count;
}

module.exports = { CLASS_FILTERS, compareRank, rankKey, filterDrivers, leaderboard, countBelow };
