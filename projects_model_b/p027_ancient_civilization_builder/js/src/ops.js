"use strict";

const {
  BASE_COST,
  DomainError,
  ERA_GATE,
  MAX_LEVEL,
  MAX_STRUCTURES,
  RES_KEYS,
  civScore,
  happiness,
  newStructure,
  population,
  production,
  scaledCost,
} = require("./domain");

const RES_CAP = 1000000000;
const ERA_LABELS = ["stone", "bronze", "iron"];

function resourceTail(state) {
  const parts = [];
  for (const key of RES_KEYS) {
    parts.push(key + "=" + state.res[key]);
  }
  return parts.join(" ");
}

function addResources(state, gains) {
  for (const key of RES_KEYS) {
    state.res[key] = Math.min(RES_CAP, state.res[key] + gains[key]);
  }
}

function createEngine(state, registry) {
  function pay(cost) {
    for (const key of RES_KEYS) {
      if (state.res[key] < cost[key]) {
        throw new DomainError("INSUFFICIENT", key);
      }
    }
    for (const key of RES_KEYS) {
      state.res[key] -= cost[key];
    }
  }

  function refresh(famine = 0) {
    state.happiness = happiness(registry.all(), famine);
    return state.happiness;
  }

  function build(id, type) {
    if (registry.count() >= MAX_STRUCTURES) {
      throw new DomainError("RANGE", "structures");
    }
    if (registry.has(id)) {
      throw new DomainError("ALREADY_EXISTS", id);
    }
    pay(scaledCost(type, 1));
    registry.add(newStructure(id, type, 1));
    refresh();
    return "BUILD id=" + id + " type=" + type + " level=1 turn=" + state.turn + " " + resourceTail(state);
  }

  function upgrade(id) {
    const st = registry.get(id);
    if (st.level >= MAX_LEVEL) {
      throw new DomainError("RANGE", "level");
    }
    pay(scaledCost(st.type, st.level + 1));
    st.level += 1;
    refresh();
    return "UPGRADE id=" + id + " level=" + st.level + " turn=" + state.turn + " " + resourceTail(state);
  }

  function demolish(id) {
    const st = registry.get(id);
    const base = BASE_COST[st.type];
    const refund = {};
    for (const key of RES_KEYS) {
      refund[key] = Math.floor((base[key] * st.level) / 2);
    }
    registry.remove(id);
    addResources(state, refund);
    refresh();
    return (
      "DEMOLISH id=" + id +
      " refund_food=" + refund.food +
      " refund_wood=" + refund.wood +
      " refund_stone=" + refund.stone +
      " refund_gold=" + refund.gold +
      " turn=" + state.turn + " " + resourceTail(state)
    );
  }

  function tick(turns) {
    const events = [];
    for (let step = 0; step < turns; step += 1) {
      for (const st of registry.all()) {
        addResources(state, production(st, state.era));
      }
      const need = Math.floor((population(registry.all()) + 2) / 4);
      let famine = 0;
      if (state.res.food < need) {
        famine = 1;
        state.res.food = 0;
      } else {
        state.res.food -= need;
      }
      state.turn += 1;
      refresh(famine);
      if (famine === 1) {
        events.push("EVENT turn=" + state.turn + " kind=famine need=" + need);
      }
      const score = civScore(registry.all(), state);
      if (state.era < 3 && score >= ERA_GATE[state.era + 1]) {
        state.era += 1;
        events.push("EVENT turn=" + state.turn + " kind=era era=" + ERA_LABELS[state.era - 1]);
      }
    }
    const summary =
      "TICK turn=" + state.turn +
      " era=" + ERA_LABELS[state.era - 1] +
      " food=" + state.res.food +
      " wood=" + state.res.wood +
      " stone=" + state.res.stone +
      " gold=" + state.res.gold +
      " population=" + population(registry.all()) +
      " happiness=" + state.happiness +
      " score=" + civScore(registry.all(), state);
    return [summary].concat(events);
  }

  return { build, upgrade, demolish, tick, refresh };
}

module.exports = { RES_CAP, resourceTail, addResources, createEngine };
