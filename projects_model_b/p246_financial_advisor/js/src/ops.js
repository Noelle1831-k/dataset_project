"use strict";

const {
  MAX_AMOUNT,
  MAX_ID,
  PRODUCTS,
  buildClient,
  compatible,
  freeBudget,
  invested,
  scoreOf,
} = require("./domain");
const { checkIdent, parseInteger } = require("./lexer");

function createEngine(registry, journal) {
  return {
    register(fields) {
      const client = buildClient(fields);
      if (registry.find(client.cid) !== undefined) {
        return { code: "DUP", lines: [] };
      }
      journal.record(registry.snapshot());
      registry.add(client);
      return {
        code: null,
        lines: [`OK REGISTER client=${client.cid} budget=${client.budget} risk=${client.risk}`],
      };
    },

    advise(fields) {
      const cid = checkIdent(fields.client, MAX_ID, false);
      const product = fields.product;
      if (!Object.prototype.hasOwnProperty.call(PRODUCTS, product)) {
        return { code: "PRODUCT", lines: [] };
      }
      const amount = parseInteger(fields.amount, 1, MAX_AMOUNT);
      const client = registry.find(cid);
      if (client === undefined) {
        return { code: "NOT_FOUND", lines: [] };
      }
      if (!compatible(client.risk, product)) {
        return { code: "POLICY", lines: [] };
      }
      if (amount > freeBudget(client)) {
        return { code: "BUDGET", lines: [] };
      }
      journal.record(registry.snapshot());
      client.allocations[product] += amount;
      const total = invested(client);
      const free = client.budget - total;
      const lines = [
        `OK ADVISE client=${client.cid} product=${product} amount=${amount} free=${free} score=${scoreOf(client)}`,
      ];
      if (client.budget > 0 && Math.floor(total * 100 / client.budget) >= 80) {
        const pct = Math.floor(total * 100 / client.budget);
        lines.push(`ALERT CONCENTRATION pct=${pct}`);
      }
      return { code: null, lines };
    },
  };
}

module.exports = { createEngine };
