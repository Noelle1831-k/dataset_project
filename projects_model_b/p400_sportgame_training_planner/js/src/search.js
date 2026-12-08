/** Predicate scans, deterministic ranking and top-K selection. */
"use strict";

function filterAthletes(athletes, sport = null) {
  if (sport === null) {
    return athletes.slice();
  }
  return athletes.filter((athlete) => athlete.sport === sport);
}

function compareAthletes(left, right) {
  if (left.total !== right.total) {
    return right.total - left.total;
  }
  if (left.completed !== right.completed) {
    return right.completed - left.completed;
  }
  if (left.athleteId < right.athleteId) {
    return -1;
  }
  if (left.athleteId > right.athleteId) {
    return 1;
  }
  return 0;
}

function rankAthletes(athletes) {
  return athletes.slice().sort(compareAthletes);
}

function topK(athletes, limit, sport = null) {
  return rankAthletes(filterAthletes(athletes, sport)).slice(0, limit);
}

function leaderboard(repository, limit, sport = null) {
  return topK(repository.allAthletes(), limit, sport);
}

function rangeScan(athletes, lowTotal, highTotal) {
  return athletes.filter(
    (athlete) => athlete.total >= lowTotal && athlete.total <= highTotal
  );
}

module.exports = { filterAthletes, compareAthletes, rankAthletes, topK, leaderboard, rangeScan };
