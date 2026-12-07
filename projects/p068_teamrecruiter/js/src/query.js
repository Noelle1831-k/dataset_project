const { hasArity, parseNonNeg, tokenOk, failure } = require("./parser");

function matchesQuery(player, role, minimumSkill, maximumCost) {
  if (player.signed) {
    return false;
  }
  if (role !== "*" && player.role !== role) {
    return false;
  }
  if (player.skill < minimumSkill) {
    return false;
  }
  if (player.cost > maximumCost) {
    return false;
  }
  return true;
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function handleQuery(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (!hasArity(parts, 4)) {
    return failure("BAD_ARGS");
  }
  const role = parts[1];
  const minimumSkill = parseNonNeg(parts[2]);
  const maximumCost = parseNonNeg(parts[3]);
  if (!tokenOk(role)) {
    return failure("BAD_ARGS");
  }
  if (minimumSkill === null || maximumCost === null) {
    return failure("BAD_NUM");
  }
  const matches = [];
  for (const player of state.unsigned()) {
    if (matchesQuery(player, role, minimumSkill, maximumCost)) {
      matches.push(player);
    }
  }
  matches.sort(compareIds);
  const lines = ["COUNT " + matches.length];
  for (const player of matches) {
    lines.push("PLAYER " + player.id + " " + player.skill + " " +
      player.potential + " " + player.cost);
  }
  return lines;
}

module.exports = { matchesQuery, handleQuery };
