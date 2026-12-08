// Filtering, stable multi-key sorting and top-K helpers.
function createSearch() {
  function filterArtifacts(finds, minValue) {
    return finds
      .filter((item) => item.value >= minValue)
      .sort((left, right) => (right.value - left.value) || (left.id - right.id));
  }

  function topArtifacts(finds, minValue, limit) {
    return filterArtifacts(finds, minValue).slice(0, limit);
  }

  function rankedRuns(runs) {
    return runs.slice().sort((left, right) => (right.score - left.score) || (left.run - right.run));
  }

  function topRuns(runs, limit) {
    return rankedRuns(runs).slice(0, limit);
  }

  function collectedCount(finds) {
    let total = 0;
    for (const item of finds) {
      if (item.collected) {
        total += 1;
      }
    }
    return total;
  }

  return { filterArtifacts, topArtifacts, rankedRuns, topRuns, collectedCount };
}

module.exports = { createSearch };
