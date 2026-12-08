"use strict";
const { parseInteger, parseId, parseKind, requireKeys, onlyKeys } = require("./lexer");
const { createFacility, createState, restoreState, statusOf } = require("./domain");
const { createRegistry } = require("./registry");
const INT_MAX = 1000000000;

function createOperations() {
  const api = {
    state: createState(),
    registry: createRegistry(),
    ready: false,

    init(args) {
      const schema = onlyKeys(args, ["budget", "target"]);
      const missing = requireKeys(args, ["budget", "target"]);
      if (schema || missing) return { lines: [], err: schema || missing };
      const budget = parseInteger(args.budget, 0, INT_MAX);
      if (budget.err) return { lines: [], err: budget.err };
      const target = parseInteger(args.target, 0, INT_MAX);
      if (target.err) return { lines: [], err: target.err };
      api.state = createState(budget.value, target.value);
      api.registry.clear();
      api.ready = true;
      return { lines: [`OK INIT budget=${budget.value} target=${target.value} reputation=0 facilities=0 version=0`], err: null };
    },

    build(args) {
      const schema = onlyKeys(args, ["id", "kind", "cost", "appeal", "capacity"]);
      const missing = requireKeys(args, ["id", "kind", "cost", "appeal", "capacity"]);
      if (schema || missing) return { lines: [], err: schema || missing };
      const fid = parseId(args.id);
      if (fid.err) return { lines: [], err: fid.err };
      const kind = parseKind(args.kind);
      if (kind.err) return { lines: [], err: kind.err };
      const cost = parseInteger(args.cost, 0, INT_MAX);
      if (cost.err) return { lines: [], err: cost.err };
      const appeal = parseInteger(args.appeal, 0, 1000);
      if (appeal.err) return { lines: [], err: appeal.err };
      const capacity = parseInteger(args.capacity, 0, 10000);
      if (capacity.err) return { lines: [], err: capacity.err };
      if (api.registry.get(fid.value)) return { lines: [], err: "DUP" };
      if (cost.value > api.state.budget) return { lines: [], err: "BUDGET" };
      api.registry.add(createFacility(fid.value, kind.value, cost.value, appeal.value, capacity.value));
      api.state.budget -= cost.value;
      return { lines: [`OK BUILD id=${fid.value} budget=${api.state.budget} facilities=${api.registry.count()}`], err: null };
    },

    update(args) {
      const schema = onlyKeys(args, ["id", "appeal", "capacity"]);
      const missing = requireKeys(args, ["id", "appeal", "capacity"]);
      if (schema || missing) return { lines: [], err: schema || missing };
      const fid = parseId(args.id);
      if (fid.err) return { lines: [], err: fid.err };
      const appeal = parseInteger(args.appeal, 0, 1000);
      if (appeal.err) return { lines: [], err: appeal.err };
      const capacity = parseInteger(args.capacity, 0, 10000);
      if (capacity.err) return { lines: [], err: capacity.err };
      if (!api.registry.update(fid.value, appeal.value, capacity.value)) return { lines: [], err: "NOTFOUND" };
      return { lines: [`OK UPDATE id=${fid.value} appeal=${appeal.value} capacity=${capacity.value}`], err: null };
    },

    remove(args) {
      const schema = onlyKeys(args, ["id"]);
      const missing = requireKeys(args, ["id"]);
      if (schema || missing) return { lines: [], err: schema || missing };
      const fid = parseId(args.id);
      if (fid.err) return { lines: [], err: fid.err };
      if (!api.registry.remove(fid.value)) return { lines: [], err: "NOTFOUND" };
      return { lines: [`OK REMOVE id=${fid.value} facilities=${api.registry.count()}`], err: null };
    },

    tick(args) {
      const schema = onlyKeys(args, ["guests", "spend"]);
      const missing = requireKeys(args, ["guests", "spend"]);
      if (schema || missing) return { lines: [], err: schema || missing };
      const guests = parseInteger(args.guests, 0, INT_MAX);
      if (guests.err) return { lines: [], err: guests.err };
      const spend = parseInteger(args.spend, 0, INT_MAX);
      if (spend.err) return { lines: [], err: spend.err };
      const items = api.registry.all();
      if (!items.length) return { lines: [], err: "EMPTY" };
      let capacity = 0;
      let appeal = 0;
      let upkeep = 0;
      for (const item of items) {
        capacity += item.capacity;
        appeal += item.appeal;
        upkeep += Math.floor(item.cost / 100) + 1;
      }
      const served = Math.min(guests.value, capacity);
      const occupancy = capacity > 0 ? Math.floor(served * 10000 / capacity) : 0;
      const quality = Math.floor(appeal / items.length) * 10;
      const satisfaction = Math.floor((occupancy + quality) / 2);
      const revenue = served * spend.value;
      const profit = revenue - upkeep;
      api.state.budget += profit;
      api.state.reputation += Math.floor(satisfaction / 10);
      api.state.ticks += 1;
      api.state.guests += served;
      api.state.revenue += revenue;
      return { lines: [`OK TICK served=${served} revenue=${revenue} profit=${profit} budget=${api.state.budget} reputation=${api.state.reputation} status=${statusOf(api.state)}`], err: null };
    },

    rollback(journal, args) {
      const schema = onlyKeys(args, ["n"]);
      const missing = requireKeys(args, ["n"]);
      if (schema || missing) return { lines: [], err: schema || missing };
      const steps = parseInteger(args.n, 0, INT_MAX);
      if (steps.err) return { lines: [], err: steps.err };
      const snapshot = journal.rollback(steps.value);
      if (!snapshot) return { lines: [], err: "ROLLBACK" };
      const restored = restoreState(snapshot);
      api.state = restored.state;
      api.registry.restore(restored.facilities);
      return { lines: [`OK ROLLBACK n=${steps.value} version=${journal.version()} facilities=${api.registry.count()} budget=${api.state.budget}`], err: null };
    },
  };
  return api;
}

module.exports = { createOperations, INT_MAX };
