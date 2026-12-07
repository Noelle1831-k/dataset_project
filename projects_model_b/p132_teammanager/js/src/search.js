"use strict";

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function filterPlayers(players, role, minRating) {
  return players.filter((player) => {
    if (role !== undefined && player.role !== role) {
      return false;
    }
    if (minRating !== undefined && player.rating < minRating) {
      return false;
    }
    return true;
  });
}

function sortPlayers(players, field, order) {
  const direction = order === "desc" ? -1 : 1;
  return players.slice().sort((left, right) => {
    if (field === "id") {
      return compareIds(left, right) * direction;
    }
    const difference = left[field] - right[field];
    if (difference !== 0) {
      return difference * direction;
    }
    return compareIds(left, right);
  });
}

function topPlayers(players, limit) {
  return players.slice().sort((left, right) => {
    if (left.rating !== right.rating) {
      return right.rating - left.rating;
    }
    if (left.form !== right.form) {
      return right.form - left.form;
    }
    return compareIds(left, right);
  }).slice(0, limit);
}

module.exports = { filterPlayers, sortPlayers, topPlayers };
