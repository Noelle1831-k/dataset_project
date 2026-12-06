function scoreTotal(event) {
  return event.homeScore + event.awayScore;
}

function sortIndices(state, indices) {
  return indices.slice().sort((left, right) => {
    const first = state.events[left];
    const second = state.events[right];
    if (first.date !== second.date) {
      return first.date - second.date;
    }
    return first.id - second.id;
  });
}

function topPlayed(state) {
  let bestId = 0;
  let bestScore = -1;
  for (const event of state.events) {
    if (!event.played) {
      continue;
    }
    const total = scoreTotal(event);
    if (total > bestScore) {
      bestScore = total;
      bestId = event.id;
    } else if (total === bestScore && (bestId === 0 || event.id < bestId)) {
      bestId = event.id;
    }
  }
  return bestId;
}

module.exports = { scoreTotal, sortIndices, topPlayed };
