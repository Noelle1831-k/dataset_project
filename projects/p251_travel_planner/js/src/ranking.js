"use strict";

const { parseInteger, parsePref, validName } = require("./parser");

const WEIGHTS = { FAST: [1000, 1], CHEAP: [1, 1000], BAL: [100, 10] };

function effMins(leg) {
  return Math.floor((leg.mins * (10000 + leg.traffic)) / 10000);
}

function buildRoutes(store, src, dst, budget) {
  const routes = [];
  const legs = store.allSorted();
  for (let i = 0; i < legs.length; i += 1) {
    const first = legs[i];
    if (first.src !== src) {
      continue;
    }
    if (first.dst === dst) {
      if (first.cost <= budget) {
        routes.push([first]);
      }
      continue;
    }
    if (first.dst === src) {
      continue;
    }
    for (let j = 0; j < legs.length; j += 1) {
      const second = legs[j];
      if (second.id === first.id) {
        continue;
      }
      if (second.src !== first.dst) {
        continue;
      }
      if (second.dst !== dst) {
        continue;
      }
      if (first.cost + second.cost <= budget) {
        routes.push([first, second]);
      }
    }
  }
  return routes;
}

function evaluate(route, pref) {
  let mins = 0;
  let cost = 0;
  let nodes = route[0].src;
  const ids = [];
  for (let i = 0; i < route.length; i += 1) {
    const leg = route[i];
    mins += effMins(leg);
    cost += leg.cost;
    nodes += ">" + leg.dst;
    ids.push(leg.id);
  }
  const weights = WEIGHTS[pref];
  const score = weights[0] * mins + weights[1] * Math.floor(cost / 100);
  return { mins, cost, score, path: nodes, ids: ids.join(",") };
}

function compareItems(a, b) {
  if (a.score !== b.score) {
    return a.score - b.score;
  }
  if (a.mins !== b.mins) {
    return a.mins - b.mins;
  }
  if (a.cost !== b.cost) {
    return a.cost - b.cost;
  }
  if (a.path < b.path) {
    return -1;
  }
  if (a.path > b.path) {
    return 1;
  }
  return 0;
}

function ranked(store, src, dst, budget, pref) {
  const items = [];
  const routes = buildRoutes(store, src, dst, budget);
  for (let i = 0; i < routes.length; i += 1) {
    items.push(evaluate(routes[i], pref));
  }
  items.sort(compareItems);
  return items;
}

function checkBudget(token) {
  const value = parseInteger(token);
  if (value === null) {
    return [null, "ERR SYNTAX"];
  }
  if (value < 0 || value > 100000000) {
    return [null, "ERR RANGE"];
  }
  return [value, null];
}

function readTarget(args) {
  const src = args[0];
  const dst = args[1];
  if (!validName(src) || !validName(dst)) {
    return [null, "ERR SYNTAX"];
  }
  if (src === dst) {
    return [null, "ERR RANGE"];
  }
  return [{ src, dst }, null];
}

function cmdPlan(store, args) {
  if (args.length !== 4) {
    return ["ERR ARGS"];
  }
  const [target, targetErr] = readTarget(args);
  if (targetErr !== null) {
    return [targetErr];
  }
  const [budget, budgetErr] = checkBudget(args[2]);
  if (budgetErr !== null) {
    return [budgetErr];
  }
  const pref = parsePref(args[3]);
  if (pref === null) {
    return ["ERR SYNTAX"];
  }
  const items = ranked(store, target.src, target.dst, budget, pref);
  if (items.length === 0) {
    return ["ERR NO_ROUTE"];
  }
  const best = items[0];
  return ["OK " + best.mins + " " + best.cost + " " + best.score + " " + best.path + " " + best.ids];
}

function cmdRank(store, args) {
  if (args.length !== 5) {
    return ["ERR ARGS"];
  }
  const [target, targetErr] = readTarget(args);
  if (targetErr !== null) {
    return [targetErr];
  }
  const [budget, budgetErr] = checkBudget(args[2]);
  if (budgetErr !== null) {
    return [budgetErr];
  }
  const pref = parsePref(args[3]);
  if (pref === null) {
    return ["ERR SYNTAX"];
  }
  const [k, kErr] = checkBudget(args[4]);
  if (kErr !== null) {
    return [kErr];
  }
  if (k < 1 || k > 10) {
    return ["ERR RANGE"];
  }
  const items = ranked(store, target.src, target.dst, budget, pref);
  if (items.length === 0) {
    return ["ERR NO_ROUTE"];
  }
  const chosen = items.slice(0, k);
  const lines = ["OK " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    const item = chosen[i];
    lines.push((i + 1) + " " + item.mins + " " + item.cost + " " + item.score + " " + item.path + " " + item.ids);
  }
  return lines;
}

module.exports = { buildRoutes, evaluate, ranked, cmdPlan, cmdRank, effMins };
