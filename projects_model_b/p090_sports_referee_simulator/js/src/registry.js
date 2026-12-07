// Indexed team repository with aggregate counters bound to one match.
const domain = require("./domain");

function createRegistry() {
  let order = [];
  let teams = {};
  let bound = false;

  function bind(match) {
    order = domain.matchIds(match);
    teams = {};
    for (const ident of order) {
      teams[ident] = match.teams[ident];
    }
    bound = true;
    return order.length;
  }

  function reset() {
    order = [];
    teams = {};
    bound = false;
  }

  function lookup(ident) {
    if (ident === undefined || ident === null) {
      return undefined;
    }
    return teams[ident];
  }

  function ids() {
    return order.slice();
  }

  function has(ident) {
    return Object.prototype.hasOwnProperty.call(teams, ident);
  }

  function disciplineValues() {
    const values = [];
    for (const ident of order) {
      values.push(teams[ident].discipline);
    }
    values.sort((left, right) => left - right);
    return values;
  }

  function top() {
    if (order.length === 0) {
      return null;
    }
    let best = null;
    for (const ident of order) {
      const team = teams[ident];
      if (best === null) {
        best = ident;
        continue;
      }
      const bestTeam = teams[best];
      if (team.discipline > bestTeam.discipline) {
        best = ident;
      } else if (team.discipline === bestTeam.discipline && ident < best) {
        best = ident;
      }
    }
    return best;
  }

  function saturated() {
    let count = 0;
    for (const ident of order) {
      if (teams[ident].discipline >= domain.DISC_MAX) {
        count += 1;
      }
    }
    return count;
  }

  function counter() {
    let flags = 0;
    let discipline = 0;
    let cards = 0;
    let goals = 0;
    for (const ident of order) {
      const team = teams[ident];
      flags += team.cards + team.fouls + team.times + team.offsides;
      discipline += team.discipline;
      cards += team.cards;
      goals += team.goals;
    }
    return { teams: order.length, flags, discipline, cards, goals };
  }

  function pair() {
    const rows = [];
    for (const ident of order) {
      rows.push(teams[ident]);
    }
    return rows;
  }

  return { bind, reset, lookup, ids, has, disciplineValues, top, saturated, counter, pair, isBound: () => bound };
}

module.exports = { createRegistry };
