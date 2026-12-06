"use strict";

const Q = require("./query");

function collect(store, cons) {
  const rows = [];
  const ids = store.idsFor(cons);
  for (let i = 0; i < ids.length; i += 1) {
    const star = store.get(ids[i]);
    if (star !== null) {
      rows.push(star);
    }
  }
  return rows;
}

function meanOf(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianOf(rows) {
  if (rows.length === 0) {
    return 0;
  }
  const ordered = rows.slice();
  ordered.sort((a, b) => {
    if (a.mag !== b.mag) {
      return a.mag - b.mag;
    }
    return a.sid < b.sid ? -1 : (a.sid > b.sid ? 1 : 0);
  });
  const index = Math.floor((ordered.length - 1) / 2);
  return ordered[index].mag;
}

function extreme(rows, wantBright) {
  if (rows.length === 0) {
    return "-";
  }
  let best = rows[0];
  for (let i = 0; i < rows.length; i += 1) {
    const star = rows[i];
    if (wantBright) {
      if (star.mag > best.mag) {
        best = star;
      } else if (star.mag === best.mag && star.sid < best.sid) {
        best = star;
      }
    } else if (star.mag < best.mag) {
      best = star;
    } else if (star.mag === best.mag && star.sid < best.sid) {
      best = star;
    }
  }
  return best.sid;
}

function summarize(store, cons) {
  const rows = collect(store, cons);
  let total = 0;
  for (let i = 0; i < rows.length; i += 1) {
    total += rows[i].mag;
  }
  const count = rows.length;
  return [count, total, meanOf(total, count), medianOf(rows),
    extreme(rows, true), extreme(rows, false)];
}

module.exports = {
  collect: collect,
  meanOf: meanOf,
  medianOf: medianOf,
  summarize: summarize,
};
