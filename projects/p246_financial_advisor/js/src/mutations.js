"use strict";

// State transitions: client creation, plan advice, deactivation and ticks.

const { Client } = require("./store");

function riskTarget(risk) {
  const table = [0, 2000, 4000, 5500, 7000, 8500];
  if (risk < 1 || risk > 5) {
    return table[3];
  }
  return table[risk];
}

function alignmentPoints(risk, equityBp, altBp) {
  const target = riskTarget(risk);
  const actual = equityBp + altBp;
  let gap = actual - target;
  if (gap < 0) {
    gap = -gap;
  }
  if (gap >= 4000) {
    return 0;
  }
  return Math.floor((4000 - gap) * 100 / 4000);
}

function coveragePoints(capital, goal, equityBp, altBp) {
  if (goal <= 0) {
    return 250;
  }
  const growthBp = (equityBp + altBp) * 3;
  const projected = Math.floor(capital * (10000 + growthBp) / 10000);
  if (projected >= goal) {
    return 400;
  }
  const ratio = Math.floor(projected * 1000 / goal);
  return Math.floor(ratio * 300 / 1000);
}

function diversityPoints(alloc) {
  let used = 0;
  for (const part of alloc) {
    if (part > 0) {
      used += 1;
    }
  }
  return used * 50;
}

function scorePlan(client, alloc) {
  const equityBp = alloc[2];
  const altBp = alloc[3];
  const base = alignmentPoints(client.risk, equityBp, altBp);
  const cover = coveragePoints(client.capital, client.goal, equityBp, altBp);
  const bonus = diversityPoints(alloc);
  const total = base + cover + bonus;
  if (total < 0) {
    return 0;
  }
  if (total > 1000) {
    return 1000;
  }
  return total;
}

function addClient(store, cid, name, risk, capital, goal) {
  if (store.byId.has(cid)) {
    return "DUP";
  }
  if (store.activeCount() >= store.capacity) {
    return "CAP";
  }
  const client = new Client(cid, name, risk, capital, goal);
  store.add(client);
  store.pushHistory({ kind: "ADDCLIENT", cid, before: null });
  return null;
}

function advise(store, cid, alloc) {
  const client = store.find(cid);
  if (client === null) {
    return "NOTFOUND";
  }
  if (!client.active) {
    return "INACTIVE";
  }
  const previous = [...client.alloc];
  const previousScore = client.score;
  client.alloc = [...alloc];
  client.score = scorePlan(client, alloc);
  store.pushHistory({
    kind: "ADVISE",
    cid,
    beforeAlloc: previous,
    beforeScore: previousScore,
  });
  return null;
}

function deleteClient(store, cid) {
  const client = store.find(cid);
  if (client === null) {
    return "NOTFOUND";
  }
  if (!client.active) {
    return "INACTIVE";
  }
  client.active = false;
  store.pushHistory({ kind: "DELCLIENT", cid, beforeActive: true });
  return null;
}

function advance(store, steps) {
  const beforeTick = store.tick;
  const beforeWealth = store.wealth;
  const caps = [];
  for (const cl of store.clients) {
    caps.push([cl.cid, cl.capital]);
  }
  let n = 0;
  while (n < steps) {
    store.tick += 1;
    for (const cl of store.clients) {
      if (!cl.active) {
        continue;
      }
      const growthBp = (cl.alloc[2] + cl.alloc[3]) * cl.risk;
      const gain = Math.floor(cl.capital * growthBp / 1000000);
      cl.capital += gain;
      const fee = Math.floor(cl.score * cl.capital / 100000);
      store.wealth += fee;
    }
    n += 1;
  }
  store.pushHistory({
    kind: "STEP",
    beforeTick,
    beforeWealth,
    caps,
  });
  return null;
}

module.exports = {
  riskTarget,
  alignmentPoints,
  coveragePoints,
  diversityPoints,
  scorePlan,
  addClient,
  advise,
  deleteClient,
  advance,
};
