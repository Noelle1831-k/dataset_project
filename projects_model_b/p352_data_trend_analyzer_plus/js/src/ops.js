// Stateful mutation service coordinating entity policy and journaling.
const domain = require("./domain");
const lexer = require("./lexer");

function createOperations(registry, journal) {
  function register(args) {
    lexer.requireArgs(args, ["id", "label"], ["id", "label"]);
    const series = domain.createSeries(args.id, args.label);
    if (series === null) {
      return domain.ST.BAD_ID;
    }
    const status = registry.add(series);
    if (status === domain.ST.OK) {
      journal.recordRegister(series.seriesId);
    }
    return status;
  }

  function ingest(args) {
    lexer.requireArgs(args, ["id", "value"], ["id", "value"]);
    if (!domain.validToken(args.id, domain.MAX_ID)) {
      return domain.ST.BAD_ID;
    }
    const series = registry.find(args.id);
    if (series === undefined) {
      return domain.ST.NOT_FOUND;
    }
    const value = lexer.parseValue(args.value);
    if (!domain.appendValue(series, value)) {
      return domain.ST.LIMIT;
    }
    journal.recordIngest(args.id);
    return domain.ST.OK;
  }

  function revise(args) {
    lexer.requireArgs(args, ["id", "point", "value"], ["id", "point", "value"]);
    if (!domain.validToken(args.id, domain.MAX_ID)) {
      return domain.ST.BAD_ID;
    }
    const series = registry.find(args.id);
    if (series === undefined) {
      return domain.ST.NOT_FOUND;
    }
    if (series.values.length === 0) {
      return domain.ST.EMPTY;
    }
    const point = lexer.parseInteger(args.point, 1, domain.MAX_POINTS);
    if (point > series.values.length) {
      return domain.ST.RANGE;
    }
    const value = lexer.parseValue(args.value);
    const oldValue = series.values[point - 1];
    series.values[point - 1] = value;
    journal.recordRevise(args.id, point - 1, oldValue);
    return domain.ST.OK;
  }

  function rollback(args) {
    lexer.requireArgs(args, ["steps"], ["steps"]);
    if (journal.size() === 0) {
      return domain.ST.EMPTY;
    }
    const steps = lexer.parseSteps(args.steps);
    if (steps > journal.size()) {
      return domain.ST.RANGE;
    }
    journal.undo(registry, steps);
    return domain.ST.OK;
  }

  return { register, ingest, revise, rollback };
}

module.exports = { createOperations };
