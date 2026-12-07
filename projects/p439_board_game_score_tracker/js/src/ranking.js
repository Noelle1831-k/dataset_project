"use strict";

function compareNames(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankedIndices(state) {
  const indices = [];
  for (let index = 0; index < state.players.length; index += 1) {
    indices.push(index);
  }
  indices.sort((left, right) => {
    const difference = state.players[right].total - state.players[left].total;
    if (difference !== 0) {
      return difference;
    }
    return compareNames(state.players[left].name, state.players[right].name);
  });
  return indices;
}

function rankOf(state, index) {
  const order = rankedIndices(state);
  for (let position = 0; position < order.length; position += 1) {
    if (order[position] === index) {
      return position + 1;
    }
  }
  return 0;
}

function leaderIndex(state) {
  const order = rankedIndices(state);
  if (order.length === 0) {
    return -1;
  }
  return order[0];
}

function topIndices(state, limit) {
  const order = rankedIndices(state);
  if (limit >= order.length) {
    return order;
  }
  return order.slice(0, limit);
}

module.exports = { compareNames, rankedIndices, rankOf, leaderIndex, topIndices };
