const {
  hasArity,
  parseNonNeg,
  parsePositive,
  tokenOk,
  failure,
} = require("./parser");
const { MAX_POOL, Player } = require("./store");
const { recordAction } = require("./history");

function handleInit(state, parts) {
  if (!hasArity(parts, 3)) {
    return failure("BAD_ARGS");
  }
  const budget = parseNonNeg(parts[1]);
  const cap = parsePositive(parts[2]);
  if (budget === null || cap === null) {
    return failure("BAD_NUM");
  }
  if (cap > 1000) {
    return failure("BAD_RANGE");
  }
  state.reset(budget, cap);
  return ["OK"];
}

function handleAdd(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (!hasArity(parts, 7)) {
    return failure("BAD_ARGS");
  }
  const pid = parts[1];
  const name = parts[2];
  const role = parts[3];
  if (!tokenOk(pid) || !tokenOk(name) || !tokenOk(role)) {
    return failure("BAD_ARGS");
  }
  const skill = parseNonNeg(parts[4]);
  const potential = parseNonNeg(parts[5]);
  const cost = parseNonNeg(parts[6]);
  if (skill === null || potential === null || cost === null) {
    return failure("BAD_NUM");
  }
  if (skill > potential || potential > 100) {
    return failure("BAD_RANGE");
  }
  if (state.find(pid) !== null) {
    return failure("DUP_ID");
  }
  if (state.players.length >= MAX_POOL) {
    return failure("POOL_FULL");
  }
  const player = new Player(pid, name, role, skill, potential, cost);
  state.addPlayer(player);
  recordAction(state, "ADD", player.copy(), state.budget, player.skill);
  return ["OK " + pid];
}

function handleSign(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (!hasArity(parts, 2)) {
    return failure("BAD_ARGS");
  }
  const player = state.find(parts[1]);
  if (player === null) {
    return failure("NOT_FOUND");
  }
  if (player.signed) {
    return failure("ALREADY_SIGNED");
  }
  if (state.rosterCount() >= state.cap) {
    return failure("CAP_FULL");
  }
  if (state.budget < player.cost) {
    return failure("NO_BUDGET");
  }
  const snapshot = player.copy();
  const previousBudget = state.budget;
  player.signed = true;
  state.budget -= player.cost;
  recordAction(state, "SIGN", snapshot, previousBudget, snapshot.skill);
  return ["OK " + state.budget + " " + state.rosterCount()];
}

function handleRelease(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (!hasArity(parts, 2)) {
    return failure("BAD_ARGS");
  }
  const player = state.find(parts[1]);
  if (player === null) {
    return failure("NOT_FOUND");
  }
  if (!player.signed) {
    return failure("NOT_SIGNED");
  }
  const index = state.findIndex(player.id);
  const snapshot = player.copy();
  const previousBudget = state.budget;
  const refund = Math.floor(player.cost / 2);
  state.removeAt(index);
  state.budget += refund;
  recordAction(state, "RELEASE", snapshot, previousBudget, snapshot.skill);
  return ["OK " + refund + " " + state.budget];
}

function handleTrain(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (!hasArity(parts, 3)) {
    return failure("BAD_ARGS");
  }
  const pid = parts[1];
  const delta = parsePositive(parts[2]);
  if (delta === null || delta > 10) {
    return failure("BAD_NUM");
  }
  const player = state.find(pid);
  if (player === null) {
    return failure("NOT_FOUND");
  }
  if (!player.signed) {
    return failure("NOT_SIGNED");
  }
  if (player.skill + delta > player.potential) {
    return failure("BAD_RANGE");
  }
  const trainCost = delta * 3;
  if (state.budget < trainCost) {
    return failure("NO_BUDGET");
  }
  const snapshot = player.copy();
  const previousBudget = state.budget;
  player.skill += delta;
  state.budget -= trainCost;
  recordAction(state, "TRAIN", snapshot, previousBudget, snapshot.skill);
  return ["OK " + player.skill + " " + state.budget];
}

module.exports = {
  handleInit,
  handleAdd,
  handleSign,
  handleRelease,
  handleTrain,
};
