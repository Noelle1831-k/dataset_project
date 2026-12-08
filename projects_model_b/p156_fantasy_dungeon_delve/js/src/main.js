// Command table and stdin -> stdout dispatcher loop.
const fs = require("fs");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const operations = require("./ops");

const TABLE = {
  INIT: "opInit",
  PLACE: "opPlace",
  DELVE: "opDelve",
  UNDO: "opUndo",
  EVAL: "opEval",
  QUERY: "opQuery",
  STATS: "opStats",
};

function dispatch(engine, tokens) {
  const command = lexer.commandOf(tokens);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  const method = TABLE[command];
  if (method === undefined) {
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  }
  const handler = engine[method];
  return { lines: handler(tokens), stop: false };
}

function createEngine() {
  return operations.createEngine(
    registryModule.createRegistry(),
    journalModule.createJournal()
  );
}

function run(text) {
  const engine = createEngine();
  const output = [];
  const rows = text.split("\n");
  for (const row of rows) {
    const tokens = lexer.splitLine(row);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(engine, tokens);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  for (const line of lines) {
    console.log(line);
  }
}

main();
