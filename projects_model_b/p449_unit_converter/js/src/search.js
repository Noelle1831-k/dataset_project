"use strict";

function filterRecords(repository, category, source) {
  return repository.list()
    .filter((record) => record.category === category &&
      (source === undefined || record.from === source))
    .sort((left, right) => left.id.localeCompare(right.id));
}

function leaderboard(repository, category, k) {
  return repository.list()
    .filter((record) => record.category === category)
    .sort((left, right) => {
      if (left.uses !== right.uses) {
        return right.uses - left.uses;
      }
      return left.id.localeCompare(right.id);
    })
    .slice(0, k);
}

function categoryTotal(repository, category) {
  return repository.list().filter((record) => record.category === category).length;
}

module.exports = { filterRecords, leaderboard, categoryTotal };
