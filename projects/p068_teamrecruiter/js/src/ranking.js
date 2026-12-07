const { hasArity, parsePositive, failure } = require("./parser");

function scoreOf(player) {
  return player.skill * 3 + player.potential * 2 - player.cost;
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

function comparePlayers(left, right) {
  const leftValue = scoreOf(left);
  const rightValue = scoreOf(right);
  if (leftValue !== rightValue) {
    return rightValue - leftValue;
  }
  if (left.skill !== right.skill) {
    return right.skill - left.skill;
  }
  if (left.potential !== right.potential) {
    return right.potential - left.potential;
  }
  return compareIds(left, right);
}

function rankPlayers(players, limit) {
  const ordered = players.slice().sort(comparePlayers);
  return ordered.slice(0, limit);
}

function handleRank(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (!hasArity(parts, 2)) {
    return failure("BAD_ARGS");
  }
  const limit = parsePositive(parts[1]);
  if (limit === null) {
    return failure("BAD_NUM");
  }
  const ranked = rankPlayers(state.unsigned(), limit);
  const lines = ["RANK " + ranked.length];
  let position = 1;
  for (const player of ranked) {
    lines.push("RANK " + position + " " + player.id + " " + scoreOf(player));
    position += 1;
  }
  return lines;
}

module.exports = { scoreOf, rankPlayers, handleRank };
