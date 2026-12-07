const MAX_RESOURCE = 1000000000;

const { COSTS, findItem, addItem } = require("./store");
const { parseUint, validKind } = require("./parser");
const { push, discardLast } = require("./history");

function checkResources(state, kind) {
  const cost = COSTS[kind];
  if (state.gold < cost.gold) {
    return "ERR NO_GOLD";
  }
  if (state.faith < cost.faith) {
    return "ERR NO_FAITH";
  }
  return null;
}

function applyBuild(state, kind, workers) {
  const err = checkResources(state, kind);
  if (err !== null) {
    return err;
  }
  const cost = COSTS[kind];
  state.gold -= cost.gold;
  state.faith -= cost.faith;
  const item = addItem(state, kind, workers);
  return "OK " + item.id;
}

function clamp(value) {
  if (value > MAX_RESOURCE) {
    return MAX_RESOURCE;
  }
  if (value < 0) {
    return 0;
  }
  return value;
}

function applyUpgrade(state, id) {
  const item = findItem(state, id);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  if (!item.active) {
    return "ERR INACTIVE";
  }
  if (item.level >= 5) {
    return "ERR MAX_LEVEL";
  }
  const cost = 15 * item.level;
  if (state.gold < cost) {
    return "ERR NO_GOLD";
  }
  state.gold -= cost;
  item.level += 1;
  return "OK " + item.id + " " + item.level;
}

function applyRaze(state, id) {
  const item = findItem(state, id);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  if (!item.active) {
    return "ERR INACTIVE";
  }
  item.active = false;
  return "OK " + item.id;
}

function totalWorkers(state) {
  let total = 0;
  for (let i = 0; i < state.items.length; i += 1) {
    if (state.items[i].active) {
      total += state.items[i].workers;
    }
  }
  return total;
}

function tickIncome(state) {
  for (let i = 0; i < state.items.length; i += 1) {
    const item = state.items[i];
    if (!item.active) {
      continue;
    }
    const workers = item.workers;
    if (item.kind === "HOUSE") {
      state.gold += workers;
      state.food += workers * 2;
    } else if (item.kind === "TEMPLE") {
      state.gold += 1;
      state.faith += workers;
    } else if (item.kind === "MARKET") {
      state.gold += workers * 3;
    }
  }
}

function applyStep(state, ticks) {
  for (let t = 0; t < ticks; t += 1) {
    state.turn += 1;
    tickIncome(state);
    const consumed = Math.floor(totalWorkers(state) / 2);
    state.food -= consumed;
    if (state.food < 0) {
      state.food = 0;
      state.famine += 1;
    }
    if (state.turn % 5 === 0) {
      state.faith = state.faith * 2;
    }
    state.gold = clamp(state.gold);
    state.food = clamp(state.food);
    state.faith = clamp(state.faith);
  }
  return "OK " + state.turn + " " + state.gold + " " + state.food + " " + state.faith;
}

function mutateOrRollback(state, action) {
  push(state);
  const out = action();
  if (out.indexOf("ERR ") === 0) {
    discardLast(state);
  }
  return out;
}

function dispatchMutation(state, verb, tokens) {
  if (verb === "BUILD") {
    const kind = validKind(tokens[1]);
    if (kind === null) {
      return "ERR BAD_KIND";
    }
    const workers = parseUint(tokens[2], 0, 99);
    if (workers === null) {
      return "ERR BAD_NUM";
    }
    return mutateOrRollback(state, () => applyBuild(state, kind, workers));
  }
  if (verb === "UPGRADE") {
    const id = parseUint(tokens[1], 0, 100000000);
    if (id === null) {
      return "ERR BAD_NUM";
    }
    return mutateOrRollback(state, () => applyUpgrade(state, id));
  }
  if (verb === "RAZE") {
    const id = parseUint(tokens[1], 0, 100000000);
    if (id === null) {
      return "ERR BAD_NUM";
    }
    return mutateOrRollback(state, () => applyRaze(state, id));
  }
  if (verb === "STEP") {
    const ticks = parseUint(tokens[1], 1, 100);
    if (ticks === null) {
      return "ERR BAD_NUM";
    }
    return mutateOrRollback(state, () => applyStep(state, ticks));
  }
  return "ERR UNKNOWN";
}

module.exports = {
  MAX_RESOURCE,
  clamp,
  checkResources,
  applyBuild,
  applyUpgrade,
  applyRaze,
  totalWorkers,
  tickIncome,
  applyStep,
  dispatchMutation,
};
