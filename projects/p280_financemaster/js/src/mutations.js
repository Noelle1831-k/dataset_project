"use strict";

const parser = require("./parser");
const store = require("./store");

function truncDiv(num, den) {
  if (den <= 0) {
    return 0;
  }
  if (num >= 0) {
    return Math.floor(num / den);
  }
  return -Math.floor(-num / den);
}

function tickRevenue(state) {
  const demandBp = 20000 - state.priceBp;
  const scaled = Math.floor((state.baseRev * demandBp) / 10000);
  const factor = 10000 + 500 * state.levels.MARKETING + 400 * state.levels.RND;
  return Math.floor((scaled * factor) / 10000);
}

function tickOpex(state) {
  const raw = 10000 - 600 * state.levels.OPS - 300 * state.levels.HR;
  const costFactor = raw > 2000 ? raw : 2000;
  return Math.floor((state.baseOpex * costFactor) / 10000);
}

function doInit(tokens, state) {
  if (!parser.arity(tokens, 3)) {
    return ["ERR SYNTAX"];
  }
  const values = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const value = parser.parseNonneg(tokens[i]);
    if (value === null) {
      return ["ERR ARG"];
    }
    if (value > store.MAX_MONEY) {
      return ["ERR RANGE"];
    }
    values.push(value);
  }
  const fresh = store.newState();
  fresh.initialized = true;
  fresh.cash = values[0];
  fresh.baseRev = values[1];
  fresh.baseOpex = values[2];
  for (const key of Object.keys(state)) {
    delete state[key];
  }
  Object.assign(state, fresh);
  return ["OK INIT " + values[0]];
}

function doStep(tokens, state) {
  if (!parser.arity(tokens, 1)) {
    return ["ERR SYNTAX"];
  }
  const count = parser.parseNonneg(tokens[1]);
  if (count === null) {
    return ["ERR ARG"];
  }
  if (count < 1 || count > 60) {
    return ["ERR RANGE"];
  }
  if (!state.initialized) {
    return ["ERR NO_INIT"];
  }
  if (state.ticks + count > store.TICK_BUDGET) {
    return ["ERR CAP"];
  }
  const revenue = tickRevenue(state);
  const opex = tickOpex(state);
  const net = revenue - opex;
  const delta = net * count;
  if (state.cash + delta < 0) {
    return ["ERR INSOLVENT"];
  }
  if (state.ticks === 0) {
    state.best = net;
    state.worst = net;
  } else {
    if (net > state.best) {
      state.best = net;
    }
    if (net < state.worst) {
      state.worst = net;
    }
  }
  let index = 0;
  while (index < count) {
    state.nets.push(net);
    index += 1;
  }
  state.ticks += count;
  state.totalRev += revenue * count;
  state.totalOpex += opex * count;
  state.cash += delta;
  return ["OK STEP " + count + " " + revenue * count + " " + opex * count + " " + delta];
}

function doInvest(tokens, state) {
  if (!parser.arity(tokens, 2)) {
    return ["ERR SYNTAX"];
  }
  const dept = parser.normalizeName(tokens[1]);
  if (!store.validDept(dept)) {
    return ["ERR ARG"];
  }
  const amount = parser.parseNonneg(tokens[2]);
  if (amount === null) {
    return ["ERR ARG"];
  }
  if (amount > store.MAX_MONEY) {
    return ["ERR RANGE"];
  }
  if (amount < 10000) {
    return ["ERR RANGE"];
  }
  if (!state.initialized) {
    return ["ERR NO_INIT"];
  }
  if (amount > state.cash) {
    return ["ERR NO_FUNDS"];
  }
  state.cash -= amount;
  state.deptInvest[dept] += amount;
  state.invested += amount;
  const level = store.levelFor(state.deptInvest[dept]);
  state.levels[dept] = level;
  return ["OK INVEST " + dept + " " + level + " " + state.deptInvest[dept] + " " + state.cash];
}

function doPrice(tokens, state) {
  if (!parser.arity(tokens, 1)) {
    return ["ERR SYNTAX"];
  }
  const price = parser.parseNonneg(tokens[1]);
  if (price === null) {
    return ["ERR ARG"];
  }
  if (price < 5000 || price > 15000) {
    return ["ERR RANGE"];
  }
  if (!state.initialized) {
    return ["ERR NO_INIT"];
  }
  state.priceBp = price;
  return ["OK PRICE " + price];
}

module.exports = { truncDiv, tickRevenue, tickOpex, doInit, doStep, doInvest, doPrice };
