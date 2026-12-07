// Command table router and stdin-to-stdout protocol loop.
const fs = require("fs");
const { createJournal } = require("./journal");
const { checkSchema, decodeInt, tokenize } = require("./lexer");
const { reportCommand } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { searchCommand } = require("./search");

function rollbackCommand(journal, repository, pairs) {
  const schemaError = checkSchema(pairs, ["n"]);
  if (schemaError) {
    return ["ERR " + schemaError];
  }
  const steps = decodeInt(pairs.n, 1, 1000);
  if (steps.error) {
    return ["ERR " + steps.error];
  }
  if (journal.depth() === 0) {
    return ["ERR EMPTY"];
  }
  const applied = journal.rollback(steps.value, repository);
  return [`OK ROLLBACK applied=${applied} seq=${journal.getSequence()}`];
}

function dispatch(command, pairs, repository, engine, journal) {
  const handlers = {
    REGISTER: engine.register,
    ADD_DISH: engine.addDish,
    BUILD: engine.build,
    UPDATE: engine.update,
    SEARCH: (args) => searchCommand(repository, args),
    REPORT: (args) => reportCommand(repository, args, checkSchema),
    ROLLBACK: (args) => rollbackCommand(journal, repository, args),
  };
  const handler = handlers[command];
  if (handler === undefined) {
    return ["ERR UNKNOWN"];
  }
  return handler(pairs);
}

function run(text) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  const lines = text.split(/\r?\n/);
  let index = 0;
  while (index < lines.length) {
    const raw = lines[index];
    index += 1;
    const trimmed = raw.trim();
    if (trimmed) {
      const head = trimmed.split(/\s+/)[0].toUpperCase();
      if (head === "EXIT" || head === "QUIT") {
        break;
      }
    }
    const parsed = tokenize(raw);
    if (parsed.error) {
      console.log("ERR " + parsed.error);
      continue;
    }
    if (parsed.empty) {
      continue;
    }
    const output = dispatch(parsed.command, parsed.pairs, repository, engine, journal);
    for (const line of output) {
      console.log(line);
    }
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  main();
}

module.exports = { rollbackCommand, dispatch, run, main };
