"use strict";
// Integer statistical rollups and canonical line formatters.

const P90 = 90;

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function percentileOf(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  let rank = Math.floor((percent * values.length + 99) / 100) - 1;
  rank = Math.max(0, Math.min(rank, values.length - 1));
  return values[rank];
}

function aggregates(pieces, counts) {
  const values = pieces.filter((piece) => piece.placed).map((piece) => piece.fit).sort((a, b) => a - b);
  const best = values.length > 0 ? values[values.length - 1] : 0;
  let bestId = 0;
  for (const piece of pieces) {
    if (piece.placed && piece.fit === best) {
      bestId = piece.id;
      break;
    }
  }
  const perfect = pieces.filter((piece) => piece.placed && piece.fit === 100).length;
  return {
    pieces: counts.pieces,
    placed: counts.placed,
    idle: counts.idle,
    mean: meanOf(values),
    median: medianOf(values),
    p90: percentileOf(values, P90),
    best,
    bestId,
    perfect,
  };
}

function renderRegister(data) {
  return `OK REGISTER id=${data.id} slot=${data.row},${data.col}`;
}

function renderStatus(kind, data) {
  return `OK ${kind} id=${data.id} rot=${data.rot} fit=${data.fit} grade=${data.grade}`;
}

function renderRemove(data) {
  return `OK REMOVE id=${data.id}`;
}

function renderRollback(data) {
  return `OK ROLLBACK applied=${data.applied} remaining=${data.remaining}`;
}

function renderFilter(pieces) {
  const lines = [`FILTER count=${pieces.length}`];
  for (const piece of pieces) {
    lines.push(`PIECE id=${piece.id} slot=${piece.row},${piece.col} rot=${piece.rot} state=${piece.state()} fit=${piece.fit}`);
  }
  lines.push("END");
  return lines;
}

function renderReport(agg) {
  return `REPORT pieces=${agg.pieces} placed=${agg.placed} idle=${agg.idle} mean=${agg.mean} median=${agg.median} p90=${agg.p90} best=${agg.best} best_id=${agg.bestId} perfect=${agg.perfect}`;
}

function renderError(code) {
  return `ERR ${code}`;
}

module.exports = {
  P90, meanOf, medianOf, percentileOf, aggregates, renderRegister, renderStatus,
  renderRemove, renderRollback, renderFilter, renderReport, renderError,
};
