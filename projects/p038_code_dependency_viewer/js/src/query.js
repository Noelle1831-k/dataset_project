"use strict";

function outNeighbors(st, mid) {
  const out = [];
  for (let i = 0; i < st.edges.length; i += 1) {
    const e = st.edges[i];
    if (e[0] === mid) {
      out.push(e[1]);
    }
  }
  out.sort();
  return out;
}

function inNeighbors(st, mid) {
  const out = [];
  for (let i = 0; i < st.edges.length; i += 1) {
    const e = st.edges[i];
    if (e[1] === mid) {
      out.push(e[0]);
    }
  }
  out.sort();
  return out;
}

function bfsPath(st, a, b) {
  if (a === b) {
    return [a];
  }
  const prev = new Map();
  prev.set(a, null);
  const queue = [a];
  let head = 0;
  while (head < queue.length) {
    const cur = queue[head];
    head += 1;
    const nbs = outNeighbors(st, cur);
    for (let i = 0; i < nbs.length; i += 1) {
      const nb = nbs[i];
      if (prev.has(nb)) {
        continue;
      }
      prev.set(nb, cur);
      if (nb === b) {
        const path = [nb];
        let node = cur;
        while (node !== null) {
          path.push(node);
          node = prev.get(node);
        }
        path.reverse();
        return path;
      }
      queue.push(nb);
    }
  }
  return null;
}

function impact(st, mid) {
  const seen = new Set([mid]);
  const queue = [mid];
  let head = 0;
  while (head < queue.length) {
    const cur = queue[head];
    head += 1;
    const nbs = inNeighbors(st, cur);
    for (let i = 0; i < nbs.length; i += 1) {
      const nb = nbs[i];
      if (seen.has(nb)) {
        continue;
      }
      seen.add(nb);
      queue.push(nb);
    }
  }
  const out = [];
  seen.forEach(function (value) {
    if (value !== mid) {
      out.push(value);
    }
  });
  out.sort();
  return out;
}

function degrees(st, mid) {
  let ind = 0;
  let outd = 0;
  for (let i = 0; i < st.edges.length; i += 1) {
    const e = st.edges[i];
    if (e[1] === mid) {
      ind += 1;
    }
    if (e[0] === mid) {
      outd += 1;
    }
  }
  return [ind, outd];
}

function listMods(st, kind) {
  const rows = [];
  const ids = st.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const m = st.get(ids[i]);
    if (kind !== "ALL" && m.kind !== kind) {
      continue;
    }
    rows.push(m);
  }
  return rows;
}

module.exports = {
  outNeighbors,
  inNeighbors,
  bfsPath,
  impact,
  degrees,
  listMods,
};
