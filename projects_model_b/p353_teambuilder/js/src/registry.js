"use strict";

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function createRegistry() {
  let teams = {};
  let athletes = {};

  function team(id) {
    return teams[id] === undefined ? null : teams[id];
  }

  function athlete(id) {
    return athletes[id] === undefined ? null : athletes[id];
  }

  function addTeam(record) {
    teams[record.id] = record;
  }

  function addAthlete(record) {
    athletes[record.id] = record;
    teams[record.team].roster.push(record.id);
  }

  function roster(teamRecord) {
    return teamRecord.roster.map((id) => athletes[id]);
  }

  function allTeams() {
    return Object.keys(teams).sort().map((id) => teams[id]);
  }

  function allAthletes() {
    return Object.keys(athletes).sort().map((id) => athletes[id]);
  }

  function snapshot() {
    return { teams: clone(teams), athletes: clone(athletes) };
  }

  function restore(state) {
    teams = clone(state.teams);
    athletes = clone(state.athletes);
  }

  return { team, athlete, addTeam, addAthlete, roster,
    allTeams, allAthletes, snapshot, restore };
}

module.exports = { createRegistry };
