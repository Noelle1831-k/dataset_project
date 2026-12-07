/* Command router and stdin/stdout loop for the TimePlan engine. */
const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const metrics = require("./metrics");

const COMMANDS = ["REGISTER", "UPDATE", "PLAN", "LOG", "REMOVE", "FILTER",
  "ROLLBACK", "REPORT", "EXIT", "QUIT"];

function handle(engine, registry, parts) {
  const command = parts[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (!COMMANDS.includes(command)) return { lines: ["ERR CMD"], stop: false };
  if (command === "REPORT") {
    if (parts.length !== 1) return { lines: ["ERR SYNTAX"], stop: false };
    return { lines: metrics.render(metrics.analyze(registry)), stop: false };
  }
  const fields = lexer.parseFields(parts.slice(1));
  if (fields === null) return { lines: ["ERR SYNTAX"], stop: false };
  const handlers = {
    REGISTER: engine.register,
    UPDATE: engine.update,
    PLAN: engine.plan,
    LOG: engine.log,
    REMOVE: engine.remove,
    FILTER: engine.filter,
    ROLLBACK: engine.rollback,
  };
  return { lines: handlers[command](fields), stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (const line of lines) {
    const parts = lexer.splitLine(line);
    if (parts.length === 0) continue;
    const result = handle(engine, registry, parts);
    for (const output of result.lines) console.log(output);
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = run();

module.exports = { handle, run };
