"use strict";

const { ProtocolError, allowedKeys, decodeInt, fieldToken } = require("./lexer");
const { buildItem, updateItem, requireId, spendOf, valueOf } = require("./domain");
const { planCandidates, filterItems } = require("./search");
const { reportLines } = require("./metrics");

function createOperations(registry, journal) {
  return {
    add(pairs) {
      const item = buildItem(pairs);
      if (registry.has(item.id)) {
        throw new ProtocolError("DUP");
      }
      journal.record(registry.snapshot());
      registry.add(item);
      return [`OK ADD id=${item.id} size=${registry.size()}`];
    },
    update(pairs) {
      allowedKeys(pairs, ["id", "qty", "cents", "priority"]);
      const id = requireId(pairs);
      const changed = updateItem(registry.get(id), pairs);
      journal.record(registry.snapshot());
      registry.put(changed);
      return [`OK UPDATE id=${id} size=${registry.size()}`];
    },
    remove(pairs) {
      allowedKeys(pairs, ["id"]);
      const id = requireId(pairs);
      registry.get(id);
      journal.record(registry.snapshot());
      registry.remove(id);
      return [`OK REMOVE id=${id} size=${registry.size()}`];
    },
    plan(pairs) {
      allowedKeys(pairs, ["budget"]);
      const budget = decodeInt(pairs, "budget", 0);
      if (budget < 0 || budget > 1000000) {
        throw new ProtocolError("ARG");
      }
      const result = planCandidates(registry.list(), budget);
      const ids = result.selected.length
        ? result.selected.map((item) => item.id).join(",")
        : "-";
      return [
        `PLAN count=${result.selected.length} spend=${result.spend} value=${result.value} ids=${ids}`,
      ];
    },
    filter(pairs) {
      allowedKeys(pairs, ["cat", "minp", "maxp"]);
      const cat = Object.prototype.hasOwnProperty.call(pairs, "cat")
        ? fieldToken(pairs, "cat")
        : null;
      const low = decodeInt(pairs, "minp", 0);
      const high = decodeInt(pairs, "maxp", 100);
      if (low < 0 || high > 100 || low > high) {
        throw new ProtocolError("ARG");
      }
      const rows = filterItems(registry.list(), cat, low, high);
      let spend = 0;
      let value = 0;
      for (const item of rows) {
        spend += spendOf(item);
        value += valueOf(item);
      }
      const lines = [`FILTER count=${rows.length} spend=${spend} value=${value}`];
      for (const item of rows) {
        lines.push(
          `ITEM id=${item.id} cat=${item.cat} qty=${item.qty} cents=${item.cents} priority=${item.priority}`
        );
      }
      return lines;
    },
    report() {
      return reportLines(registry);
    },
    rollback(pairs) {
      allowedKeys(pairs, ["steps"]);
      const steps = decodeInt(pairs, "steps", 1);
      if (steps < 1 || steps > 32) {
        throw new ProtocolError("ARG");
      }
      const result = journal.rollback(steps);
      registry.restore(result.snapshot);
      return [`ROLLBACK steps=${result.applied} size=${journal.size()}`];
    },
  };
}

module.exports = { createOperations };
