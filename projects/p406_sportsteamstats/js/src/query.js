"use strict";

function byId(app, gid) {
  return app.store.find(gid);
}

function listAll(app) {
  return app.store.allGames();
}

function filterTeam(app, team) {
  return app.store.byTeam(team);
}

function filterMinGoals(app, floor) {
  const rows = [];
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    if (all[i].goals >= floor) {
      rows.push(all[i]);
    }
  }
  return rows;
}

function filterRange(app, low, high) {
  const rows = [];
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    if (all[i].gid < low || all[i].gid > high) {
      continue;
    }
    rows.push(all[i]);
  }
  return rows;
}

function filterPossession(app, floor) {
  const rows = [];
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    if (all[i].possession >= floor) {
      rows.push(all[i]);
    }
  }
  return rows;
}

function uniqueTeams(app) {
  return app.store.teams();
}

function countMatching(app, team, minGoals) {
  let total = 0;
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    const game = all[i];
    if (team !== null && game.team !== team) {
      continue;
    }
    if (game.goals < minGoals) {
      continue;
    }
    total += 1;
  }
  return total;
}

function totalGoals(app, team) {
  let total = 0;
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    if (team !== null && team !== undefined && all[i].team !== team) {
      continue;
    }
    total += all[i].goals;
  }
  return total;
}

function bestByGoals(app) {
  let best = null;
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    const game = all[i];
    if (best === null) {
      best = game;
      continue;
    }
    if (game.goals > best.goals) {
      best = game;
    } else if (game.goals === best.goals && game.gid < best.gid) {
      best = game;
    }
  }
  return best;
}

module.exports = {
  byId,
  listAll,
  filterTeam,
  filterMinGoals,
  filterRange,
  filterPossession,
  uniqueTeams,
  countMatching,
  totalGoals,
  bestByGoals,
};
