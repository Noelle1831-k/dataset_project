"use strict";
const { CATEGORIES, createSite } = require("./domain");
const { parseInteger, validToken } = require("./lexer");
function failure(code) {
  return { ok: false, lines: [`ERR ${code}`] };
}
function createOperations(registry, journal) {
  function register(args) {
    if (args.length !== 6) {
      return failure("BAD_ARG");
    }
    const [sid, country, city, category, ratingText, costText] = args;
    if (!validToken(sid) || !validToken(country) || !validToken(city)) {
      return failure("BAD_ARG");
    }
    const rating = parseInteger(ratingText, 0, 100);
    const cost = parseInteger(costText, 0, 1000000);
    if (rating === null || cost === null) {
      return failure("BAD_ARG");
    }
    const site = createSite(sid, country, city, category, rating, cost);
    if (site === null) {
      return failure("BAD_CATEGORY");
    }
    if (!registry.add(site)) {
      return failure("DUP_ID");
    }
    journal.record();
    return { ok: true, lines: [`OK REGISTER ${sid}`] };
  }
  function update(args) {
    if (args.length !== 3) {
      return failure("BAD_ARG");
    }
    const [sid, field, value] = args;
    const site = registry.get(sid);
    if (site === undefined) {
      return failure("NOT_FOUND");
    }
    if (!["country", "city", "category", "rating", "cost"].includes(field)) {
      return failure("BAD_FIELD");
    }
    let parsed;
    if (field === "rating") {
      parsed = parseInteger(value, 0, 100);
    } else if (field === "cost") {
      parsed = parseInteger(value, 0, 1000000);
    } else if (field === "category") {
      parsed = CATEGORIES.includes(value) ? value : null;
    } else {
      parsed = validToken(value) ? value : null;
    }
    if (parsed === null) {
      return failure("BAD_ARG");
    }
    site[field] = parsed;
    journal.record();
    return { ok: true, lines: [`OK UPDATE ${sid} ${field}`] };
  }
  function remove(args) {
    if (args.length !== 1) {
      return failure("BAD_ARG");
    }
    if (!registry.remove(args[0])) {
      return failure("NOT_FOUND");
    }
    journal.record();
    return { ok: true, lines: [`OK REMOVE ${args[0]}`] };
  }
  function rollback(args) {
    if (args.length > 1) {
      return failure("BAD_ARG");
    }
    const steps = args.length === 0 ? 1 : parseInteger(args[0], 0, 10000);
    if (steps === null) {
      return failure("BAD_ARG");
    }
    const size = journal.rollback(steps);
    if (size === null) {
      return failure("RANGE");
    }
    return { ok: true, lines: [`OK ROLLBACK ${steps} ${size}`] };
  }
  return { register, update, remove, rollback };
}
module.exports = { createOperations };
