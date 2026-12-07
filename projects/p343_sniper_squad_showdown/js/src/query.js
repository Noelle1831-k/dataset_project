"use strict";

const parser = require("./parser");
const store = require("./store");

function querySnipers(state) {
  const out = [];
  for (let i = 0; i < state.snipers.length; i += 1) {
    const s = state.snipers[i];
    let line = "SNIPER " + s.id + " " + s.skill + " " + s.rifle + " " + s.ammo;
    line += " " + s.kills + " " + s.misses + " " + s.score + " " + s.status;
    out.push(line);
  }
  if (out.length === 0) {
    out.push("SNIPER EMPTY");
  }
  return out;
}

function queryTargets(state) {
  const out = [];
  for (let i = 0; i < state.targets.length; i += 1) {
    const t = state.targets[i];
    out.push("TARGET " + t.id + " " + t.x + " " + t.y + " " + t.value + " " +
      t.armor + " " + t.state);
  }
  if (out.length === 0) {
    out.push("TARGET EMPTY");
  }
  return out;
}

function queryFind(state, toks) {
  if (toks.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const floor = parser.parseRange(toks[2], 0, 100);
  if (!floor.ok) {
    return ["ERR DOMAIN"];
  }
  const matched = [];
  for (let i = 0; i < state.snipers.length; i += 1) {
    if (state.snipers[i].skill >= floor.value) {
      matched.push(state.snipers[i]);
    }
  }
  if (matched.length === 0) {
    return ["FIND EMPTY"];
  }
  matched.sort(function (a, b) {
    if (a.skill !== b.skill) {
      return b.skill - a.skill;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  const out = [];
  for (let i = 0; i < matched.length; i += 1) {
    out.push("FIND " + matched[i].id + " " + matched[i].skill + " " + matched[i].rifle);
  }
  return out;
}

function queryState(state) {
  const active = store.countTargets(state, "ACTIVE");
  const eliminated = store.countTargets(state, "ELIMINATED");
  const escaped = store.countTargets(state, "ESCAPED");
  return [
    "STATE mission " + state.mission + " difficulty " + state.difficulty +
      " tick " + state.tick + " limit " + state.tick_limit +
      " status " + state.status + " alert " + state.alert,
    "STATE snipers " + state.snipers.length + " targets " + state.targets.length +
      " active " + active + " eliminated " + eliminated + " escaped " + escaped,
  ];
}

function dispatch(state, toks) {
  if (toks.length < 2) {
    return ["ERR SYNTAX"];
  }
  const sub = toks[1].toUpperCase();
  if (sub === "SNIPERS") {
    if (toks.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return querySnipers(state);
  }
  if (sub === "TARGETS") {
    if (toks.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return queryTargets(state);
  }
  if (sub === "RANK") {
    const ranking = require("./ranking");
    return ranking.queryRank(state, toks);
  }
  if (sub === "FIND") {
    return queryFind(state, toks);
  }
  if (sub === "STATE") {
    if (toks.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return queryState(state);
  }
  if (sub === "STATS") {
    if (toks.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const analytics = require("./analytics");
    return analytics.queryStats(state);
  }
  return ["ERR UNKNOWN"];
}

module.exports = {
  querySnipers,
  queryTargets,
  queryFind,
  queryState,
  dispatch,
};
