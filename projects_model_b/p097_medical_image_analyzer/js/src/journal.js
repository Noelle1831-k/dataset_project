"use strict";

function copyStudy(study) {
  return {
    ident: study.ident,
    modality: study.modality,
    region: study.region,
    quality: study.quality,
    lesions: study.lesions.map((item) => ({
      kind: item.kind,
      size: item.size,
      confidence: item.confidence,
    })),
    analyzed: study.analyzed,
  };
}

function createJournal(limit = 64) {
  let snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot().map(copyStudy));
    if (snapshots.length > limit) snapshots.shift();
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (snapshots.length === 0) {
      return { actual: null, remaining: 0 };
    }
    const actual = Math.min(steps, snapshots.length);
    const index = snapshots.length - actual;
    const restored = snapshots[index].map(copyStudy);
    registry.restore(restored);
    snapshots = snapshots.slice(0, index);
    return { actual, remaining: snapshots.length };
  }

  return { record, depth, rollback };
}

module.exports = { createJournal, copyStudy };
