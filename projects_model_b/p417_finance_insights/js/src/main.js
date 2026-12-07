// CommonJS stdin/stdout router.
const fs = require("fs");
const { tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createOperationEngine } = require("./ops");

function dispatch(engine, command, args) {
  if (command === "ACCOUNT") return engine.account(args);
  if (command === "RECORD") return engine.record(args);
  if (command === "UPDATE") return engine.update(args);
  if (command === "REMOVE") return engine.remove(args);
  if (command === "ROLLBACK") return engine.rollback(args);
  if (command === "FILTER") return engine.filter(args);
  if (command === "REPORT") return engine.report(args);
  return ["ERR UNKNOWN"];
}

function run(text) {
  const registry = createRegistry();
  const engine = createOperationEngine(registry);
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const parsed = tokenize(raw);
    if (!parsed) continue;
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (parsed.args.length > 0) console.log("ERR SYNTAX");
      break;
    }
    for (const line of dispatch(engine, parsed.command, parsed.args)) {
      console.log(line);
    }
  }
}

const input = fs.readFileSync(0, "utf8");
run(input);
