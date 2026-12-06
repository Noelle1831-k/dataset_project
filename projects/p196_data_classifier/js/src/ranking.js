"use strict";

function nearest(neighbors, limit) {
  const ordered = neighbors.slice().sort((a, b) => {
    if (a.distance !== b.distance) {
      return a.distance - b.distance;
    }
    if (a.sampleId === b.sampleId) {
      return 0;
    }
    return a.sampleId < b.sampleId ? -1 : 1;
  });
  if (limit <= 0) {
    return [];
  }
  return ordered.slice(0, limit);
}

function rankClasses(metrics) {
  return metrics.slice().sort((a, b) => {
    if (a.precision !== b.precision) {
      return b.precision - a.precision;
    }
    if (a.support !== b.support) {
      return b.support - a.support;
    }
    return a.label - b.label;
  });
}

function bestClass(metrics) {
  const ranked = rankClasses(metrics);
  return ranked.length > 0 ? ranked[0] : null;
}

module.exports = { nearest, rankClasses, bestClass };
