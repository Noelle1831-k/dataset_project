// Table-driven CommonJS command router and stdin loop.
const fs = require("fs");
const { ProtocolError, tokenize, requireFields } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

const HANDLERS = {
  REGISTER: "register",
  RECORD: "record",
  UPDATE: "update",
  REMOVE: "remove",
  REPORT: "report",
  RANK: "rank",
  ROLLBACK: "rollback",
};

function dispatch(command, fields, engine) {
  if (command === "EXIT" || command === "QUIT") {
    requireFields(fields);
    return { lines: [], stop: true };
  }
  const method = HANDLERS[command];
  if (method === undefined) throw new ProtocolError("E_SYNTAX", "command");
  return { lines: engine[method](fields), stop: false };
}

function run(input, engine) {
  const physical = input.split(/\r?\n/);
  for (const raw of physical) {
    try {
      const parsed = tokenize(raw);
      if (parsed === null) continue;
      const result = dispatch(parsed.command, parsed.fields, engine);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      console.log(`ERR ${error instanceof ProtocolError ? error.code : "E_INTERNAL"}`);
    }
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  run(fs.readFileSync(0, "utf8"), engine);
  process.exitCode = 0;
}

if (require.main === module) main();

module.exports = { dispatch, run, main };
