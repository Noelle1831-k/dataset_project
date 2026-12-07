"use strict";

const { metricValue } = require("./domain");

function createRegistry() {
  const teams = new Map();

  function add(team) {
    teams.set(team.name, team);
  }

  function remove(name) {
    teams.delete(name);
  }

  function get(name) {
    return teams.get(name);
  }

  function has(name) {
    return teams.has(name);
  }

  function size() {
    return teams.size;
  }

  function ordered() {
    return Array.from(teams.values()).sort((left, right) => {
      if (left.name < right.name) return -1;
      if (left.name > right.name) return 1;
      return 0;
    });
  }

  function rank(metric) {
    return Array.from(teams.values()).map((team) => ({
      name: team.name,
      value: metricValue(team, metric),
    })).sort((left, right) => (right.value - left.value) || (left.name < right.name ? -1 : 1));
  }

  function totals() {
    let total = 0;
    for (const team of teams.values()) total += team.points;
    return total;
  }

  return { add, remove, get, has, size, ordered, rank, totals, values: () => Array.from(teams.values()) };
}

module.exports = { createRegistry };
