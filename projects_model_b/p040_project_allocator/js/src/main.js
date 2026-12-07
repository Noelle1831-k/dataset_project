/* stdin-to-stdout table router for the Project Allocator engine. */
const fs = require("fs");
const { commandOf, tokenize } = require("./lexer");
const { createOperationEngine } = require("./ops");

const ROUTES = {
  INIT: (engine, tokens) => engine.init(tokens),
  ROLE: (engine, tokens) => engine.role(tokens),
  ASSIGN: (engine, tokens) => engine.assign(tokens),
  ADVANCE: (engine, tokens) => engine.advance(tokens),
  UNDO: (engine, tokens) => engine.undo(tokens),
  FILTER: (engine, tokens) => engine.filter(tokens),
  REPORT: (engine, tokens) => engine.report(tokens),
};

function handleLine(engine, raw) {
  const tokens = tokenize(raw);
  if (tokens.length === 0) return { stop: false, lines: [] };
  const command = commandOf(tokens);
  if (command === "EXIT" || command === "QUIT") {
    return { stop: true, lines: [] };
  }
  const handler = ROUTES[command];
  if (handler === undefined) return { stop: false, lines: ["ERR CMD"] };
  return { stop: false, lines: handler(engine, tokens) };
}

function run(input) {
  const engine = createOperationEngine();
  const output = [];
  const rows = input.split("\n");
  for (let index = 0; index < rows.length; index += 1) {
    const result = handleLine(engine, rows[index]);
    if (result.stop) break;
    for (const line of result.lines) output.push(line);
  }
  return output.length ? output.join("\n") + "\n" : "";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.stdout.write(run(input));
}

main();
module.exports = { handleLine, run, ROUTES };
