"use strict";

// Filtering, range scans, listing and predicate matching over clients.

function matchRisk(client, risk) {
  if (risk === null) {
    return true;
  }
  return client.risk === risk;
}

function matchActive(client) {
  return client.active;
}

function selectClients(store, risk) {
  const picked = [];
  for (const cl of store.clients) {
    if (!matchActive(cl)) {
      continue;
    }
    if (!matchRisk(cl, risk)) {
      continue;
    }
    picked.push(cl);
  }
  return picked;
}

function rangeScan(store, lowCap, highCap) {
  const hits = [];
  let i = 0;
  while (i < store.clients.length) {
    const cl = store.clients[i];
    i += 1;
    if (!cl.active) {
      continue;
    }
    if (cl.capital < lowCap) {
      continue;
    }
    if (cl.capital > highCap) {
      continue;
    }
    hits.push(cl);
  }
  return hits;
}

function findByName(store, name) {
  for (const cl of store.clients) {
    if (cl.active && cl.name === name) {
      return cl;
    }
  }
  return null;
}

function clientLine(client) {
  const active = client.active ? 1 : 0;
  return "CLIENT " + client.cid + " " + client.name + " " + client.risk +
    " " + active + " " + client.capital + " " + client.goal + " " + client.score;
}

function allocLine(client) {
  return "ALLOC " + client.alloc[0] + " " + client.alloc[1] +
    " " + client.alloc[2] + " " + client.alloc[3];
}

function distinctRisks(store) {
  const seen = new Set();
  for (const cl of store.clients) {
    if (cl.active) {
      seen.add(cl.risk);
    }
  }
  return Array.from(seen).sort((a, b) => a - b);
}

module.exports = {
  matchRisk,
  matchActive,
  selectClients,
  rangeScan,
  findByName,
  clientLine,
  allocLine,
  distinctRisks,
};
