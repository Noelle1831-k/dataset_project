"use strict";

const { rankColors, formatRanking, medianValue, nearestPercentile } = require("./search");

function createMetrics(repository) {
  function counts() {
    return repository.colorCounts();
  }

  function meanX100(values) {
    let total = 0;
    for (const value of values) {
      total += value;
    }
    return values.length === 0 ? 0 : Math.floor((total * 100) / values.length);
  }

  function spread(values) {
    if (values.length === 0) {
      return 0;
    }
    return Math.max(...values) - Math.min(...values);
  }

  function render() {
    const state = repository.summaryState();
    const values = counts();
    const ranking = formatRanking(rankColors(values), 3);
    return "OK REPORT status=" + state.status + " size=" + state.size +
      " colors=" + state.colors + " moves_left=" + state.movesLeft +
      " score=" + state.score + " cleared=" + state.cleared +
      " target=" + state.target + " mean_x100=" + meanX100(values) +
      " median=" + medianValue(values) + " p90=" +
      nearestPercentile(values, 90) + " span=" + spread(values) +
      " max_combo=" + repository.maxCombo + " top=" + ranking;
  }

  return { counts, meanX100, spread, render };
}

module.exports = { createMetrics };
