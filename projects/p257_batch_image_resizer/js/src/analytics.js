const store = require("./store");

function collectStats(state) {
  const values = {
    total: state.images.size, pending: 0, done: 0,
    donePixels: 0, doneBytes: 0, sourceBytes: 0, saved: 0,
    avgBp: 0, bestId: 0,
  };
  for (const item of state.images.values()) {
    if (item.status === "PENDING") {
      values.pending += 1;
      continue;
    }
    values.done += 1;
    values.donePixels += item.outW * item.outH;
    values.doneBytes += item.outBytes;
    values.sourceBytes += store.sourceBytes(item);
  }
  values.saved = values.sourceBytes - values.doneBytes;
  if (values.sourceBytes > 0) {
    values.avgBp = Math.floor(values.doneBytes * 10000 / values.sourceBytes);
  }
  let bestValue = 0;
  for (const item of state.images.values()) {
    if (item.status !== "DONE") {
      continue;
    }
    if (values.bestId === 0 || item.saved > bestValue) {
      values.bestId = item.imageId;
      bestValue = item.saved;
    } else if (item.saved === bestValue && item.imageId < values.bestId) {
      values.bestId = item.imageId;
    }
  }
  return values;
}

function statsLine(state) {
  const values = collectStats(state);
  return "STATS total=" + values.total +
    " pending=" + values.pending +
    " done=" + values.done +
    " done_pixels=" + values.donePixels +
    " done_bytes=" + values.doneBytes +
    " source_bytes=" + values.sourceBytes +
    " saved=" + values.saved +
    " avg_bp=" + values.avgBp +
    " best_id=" + values.bestId;
}

function averagePixels(state) {
  const values = collectStats(state);
  if (values.done === 0) {
    return 0;
  }
  return Math.floor(values.donePixels / values.done);
}

function savingBand(state) {
  const values = collectStats(state);
  if (values.sourceBytes === 0) {
    return "EMPTY";
  }
  if (values.saved > 0) {
    return "POSITIVE";
  }
  if (values.saved < 0) {
    return "NEGATIVE";
  }
  return "ZERO";
}

module.exports = { collectStats, statsLine, averagePixels, savingBand };
