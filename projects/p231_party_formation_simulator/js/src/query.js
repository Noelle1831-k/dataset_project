"use strict";

const { MAX_HEROES, parseInteger, validId, validMetric, validRole } = require("./parser");
const { metricValue } = require("./ranking");

function formatHero(hero) {
  return hero.hid + " " + hero.role + " " + hero.atk + " " + hero.dfn +
    " " + hero.util + " " + hero.name;
}

function listing(arr) {
  const lines = ["LIST " + arr.length];
  for (let i = 0; i < arr.length; i += 1) {
    lines.push(formatHero(arr[i]));
  }
  return lines;
}

function queryAll(store) {
  return listing(store.sortedHeroes());
}

function queryRole(store, role) {
  const arr = [];
  const heroes = store.sortedHeroes();
  for (let i = 0; i < heroes.length; i += 1) {
    if (heroes[i].role === role) {
      arr.push(heroes[i]);
    }
  }
  return listing(arr);
}

function queryRange(store, low, high) {
  const arr = [];
  const heroes = store.sortedHeroes();
  for (let i = 0; i < heroes.length; i += 1) {
    const total = heroes[i].total();
    if (total >= low && total <= high) {
      arr.push(heroes[i]);
    }
  }
  return listing(arr);
}

function queryId(store, hid) {
  const hero = store.find(hid);
  if (hero === null) {
    return ["ERR NOENT"];
  }
  return ["HERO " + formatHero(hero)];
}

function queryTop(store, k, metric) {
  const arr = store.sortedHeroes();
  arr.sort((left, right) => {
    const lv = metricValue(left, metric);
    const rv = metricValue(right, metric);
    if (lv !== rv) {
      return rv - lv;
    }
    return left.hid < right.hid ? -1 : left.hid > right.hid ? 1 : 0;
  });
  if (k < arr.length) {
    arr.length = k;
  }
  const lines = ["TOP " + metric + " " + arr.length];
  for (let i = 0; i < arr.length; i += 1) {
    lines.push(arr[i].hid + " " + metricValue(arr[i], metric));
  }
  return lines;
}

function queryCommand(store, args) {
  if (args.length === 0) {
    return ["ERR ARGS"];
  }
  const sub = args[0];
  if (sub === "ALL") {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    return queryAll(store);
  }
  if (sub === "ROLE") {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    if (!validRole(args[1])) {
      return ["ERR ROLE"];
    }
    return queryRole(store, args[1]);
  }
  if (sub === "RANGE") {
    if (args.length !== 3) {
      return ["ERR ARGS"];
    }
    const low = parseInteger(args[1]);
    const high = parseInteger(args[2]);
    if (!(low.ok && high.ok)) {
      return ["ERR RANGE"];
    }
    if (low.value < 0 || high.value < 0 || low.value > high.value) {
      return ["ERR RANGE"];
    }
    return queryRange(store, low.value, high.value);
  }
  if (sub === "TOP") {
    if (args.length !== 3) {
      return ["ERR ARGS"];
    }
    const parsed = parseInteger(args[1]);
    if (!parsed.ok || parsed.value < 1 || parsed.value > MAX_HEROES) {
      return ["ERR K"];
    }
    if (!validMetric(args[2])) {
      return ["ERR ARGS"];
    }
    return queryTop(store, parsed.value, args[2]);
  }
  if (sub === "ID") {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    if (!validId(args[1])) {
      return ["ERR ID"];
    }
    return queryId(store, args[1]);
  }
  return ["ERR CMD"];
}

module.exports = { queryCommand, formatHero };
