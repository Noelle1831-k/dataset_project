"use strict";

function comesBefore(left, right) {
  if (left.value !== right.value) {
    return left.value > right.value;
  }
  if (left.weight !== right.weight) {
    return left.weight < right.weight;
  }
  return left.id < right.id;
}

function orderedEligible(state, treasures) {
  const ordered = [];
  for (let index = 0; index < treasures.length; index += 1) {
    if (!state.revealed[index] || state.collected[index]) {
      continue;
    }
    let position = ordered.length;
    for (let scan = 0; scan < ordered.length; scan += 1) {
      if (comesBefore(treasures[index], treasures[ordered[scan]])) {
        position = scan;
        break;
      }
    }
    ordered.splice(position, 0, index);
  }
  return ordered;
}

function rankCommand(state, limit, treasures) {
  const eligible = orderedEligible(state, treasures);
  const shown = Math.min(limit, eligible.length);
  console.log(`RANK ${shown}`);
  for (let position = 0; position < shown; position += 1) {
    const item = treasures[eligible[position]];
    console.log(`${position + 1} ${item.id} ${item.value} ${item.weight} ${item.site}`);
  }
}

module.exports = { rankCommand };
