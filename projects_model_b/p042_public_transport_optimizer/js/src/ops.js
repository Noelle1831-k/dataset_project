"use strict";
const { CliError, decodeFields, parseId, parseIntValue } = require("./lexer");
const { REGISTER_KEYS, UPDATE_KEYS, createRoute, scoreRoute, updateRoute } = require("./domain");
function createOperationEngine(registry, journal) {
  return {
    register(tokens) {
      const fields = decodeFields(tokens, REGISTER_KEYS, REGISTER_KEYS);
      const route = createRoute(fields);
      registry.add(route);
      journal.commit("REGISTER " + route.id);
      return "OK REGISTER " + route.id + " score=" + scoreRoute(route);
    },
    update(tokens) {
      const allowed = ["id"].concat(UPDATE_KEYS);
      const fields = decodeFields(tokens, allowed, ["id"]);
      const id = parseId(fields.id);
      delete fields.id;
      if (Object.keys(fields).length < 1) throw new CliError("ERR_ARG");
      const route = updateRoute(registry.get(id), fields);
      registry.replace(route);
      journal.commit("UPDATE " + id);
      return "OK UPDATE " + id + " score=" + scoreRoute(route);
    },
    remove(tokens) {
      const fields = decodeFields(tokens, ["id"], ["id"]);
      const id = parseId(fields.id);
      registry.remove(id);
      journal.commit("REMOVE " + id);
      return "OK REMOVE " + id;
    },
    rollback(tokens) {
      const fields = decodeFields(tokens, ["n"], ["n"]);
      const steps = parseIntValue(fields.n, 1, 1000);
      journal.rollback(steps);
      return "OK ROLLBACK " + steps + " routes=" + registry.count();
    },
  };
}
module.exports = { createOperationEngine };
