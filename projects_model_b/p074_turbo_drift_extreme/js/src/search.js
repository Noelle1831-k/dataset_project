"use strict";

const { LexError, parseInteger, requireKeys } = require("./lexer");
const { normalizeCar } = require("./domain");
const { formatItem, formatRank } = require("./metrics");

function rankDrivers(drivers) {
  return drivers.slice().sort((left, right) => {
    if (right.best !== left.best) return right.best - left.best;
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
  });
}

function applyPredicates(drivers, car, minScore) {
  return drivers.filter((driver) => {
    if (car !== null && driver.car !== car) return false;
    if (minScore !== null && driver.best < minScore) return false;
    return true;
  });
}

function executeFilter(repository, fields) {
  requireKeys(fields, [], ["car", "min_score"]);
  let car = null;
  if (Object.prototype.hasOwnProperty.call(fields, "car")) {
    car = normalizeCar(fields.car);
    if (car === null) throw new LexError("bad car");
  }
  let minScore = null;
  if (Object.prototype.hasOwnProperty.call(fields, "min_score")) {
    minScore = parseInteger(fields.min_score, 0, 1000000);
  }
  const matches = applyPredicates(repository.allDrivers(), car, minScore);
  const lines = ["OK FILTER " + matches.length];
  for (const driver of matches) lines.push(formatItem(driver));
  return { ok: true, lines, stop: false };
}

function executeLeaderboard(repository, fields) {
  requireKeys(fields, [], ["n"]);
  const limit = Object.prototype.hasOwnProperty.call(fields, "n")
    ? parseInteger(fields.n, 1, 64) : 5;
  const ranked = rankDrivers(repository.allDrivers()).slice(0, limit);
  const lines = ["OK LEADERBOARD " + ranked.length];
  ranked.forEach((driver, index) => lines.push(formatRank(index + 1, driver)));
  return { ok: true, lines, stop: false };
}

module.exports = { rankDrivers, applyPredicates, executeFilter, executeLeaderboard };
