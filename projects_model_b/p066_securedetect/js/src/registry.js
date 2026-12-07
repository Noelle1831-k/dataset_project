"use strict";

const { LexError } = require("./lexer");

function createRegistry() {
  const registry = {
    records: Object.create(null),
    revision: 0,

    add(threat) {
      if (registry.records[threat.ident] !== undefined) {
        throw new LexError("DUPLICATE");
      }
      registry.records[threat.ident] = threat;
      registry.revision += 1;
    },

    get(ident) {
      const threat = registry.records[ident];
      if (threat === undefined) {
        throw new LexError("NOT_FOUND");
      }
      return threat;
    },

    replace(threat) {
      if (registry.records[threat.ident] === undefined) {
        throw new LexError("NOT_FOUND");
      }
      registry.records[threat.ident] = threat;
      registry.revision += 1;
    },

    remove(ident) {
      const threat = registry.get(ident);
      delete registry.records[ident];
      registry.revision += 1;
      return threat;
    },

    clone() {
      const copy = createRegistry();
      copy.records = Object.assign(Object.create(null), registry.records);
      copy.revision = registry.revision;
      return copy;
    },

    ordered() {
      return Object.keys(registry.records).sort().map((ident) => registry.records[ident]);
    },

    counts() {
      const values = Object.keys(registry.records).map((ident) => registry.records[ident]);
      let open = 0;
      let mitigated = 0;
      let ignored = 0;
      let alerts = 0;
      for (const threat of values) {
        if (threat.status === "OPEN") {
          open += 1;
        } else if (threat.status === "MITIGATED") {
          mitigated += 1;
        } else if (threat.status === "IGNORED") {
          ignored += 1;
        }
        if (threat.severity * 2000 + Math.floor(threat.confidence / 2) >= 12000) {
          alerts += 1;
        }
      }
      return [values.length, open, mitigated, ignored, alerts];
    },

    restore(snapshot) {
      registry.records = Object.assign(Object.create(null), snapshot.records);
      registry.revision = snapshot.revision;
    },
  };
  return registry;
}

module.exports = { createRegistry };
