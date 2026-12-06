"use strict";

function brightestFirst(rows) {
  const ordered = rows.slice();
  ordered.sort((a, b) => {
    if (a.mag !== b.mag) {
      return b.mag - a.mag;
    }
    if (a.sid < b.sid) {
      return -1;
    }
    if (a.sid > b.sid) {
      return 1;
    }
    return 0;
  });
  return ordered;
}

function listRange(store, cons, low, high) {
  const rows = [];
  const ids = store.idsFor(cons);
  for (let i = 0; i < ids.length; i += 1) {
    const star = store.get(ids[i]);
    if (star === null) {
      continue;
    }
    if (star.mag < low || star.mag > high) {
      continue;
    }
    rows.push(star);
  }
  return brightestFirst(rows);
}

function zoomBox(store, ra0, ra1, dec0, dec1) {
  const hits = [];
  for (const star of store.stars.values()) {
    if (star.ra < ra0 || star.ra > ra1) {
      continue;
    }
    if (star.dec < dec0 || star.dec > dec1) {
      continue;
    }
    hits.push(star);
  }
  let best = null;
  for (let i = 0; i < hits.length; i += 1) {
    const star = hits[i];
    if (best === null) {
      best = star;
      continue;
    }
    if (star.mag > best.mag) {
      best = star;
    } else if (star.mag === best.mag && star.sid < best.sid) {
      best = star;
    }
  }
  return [hits.length, best];
}

function constellationTotal(store, cons) {
  if (cons === "*") {
    return store.size();
  }
  const table = store.constellationMap();
  const bucket = table.get(cons);
  if (bucket === undefined) {
    return 0;
  }
  return bucket.length;
}

module.exports = {
  listRange: listRange,
  zoomBox: zoomBox,
  constellationTotal: constellationTotal,
};
