// Command router and deterministic stdin-to-stdout engine loop.
const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function handleFilter(context, args) {
  if (args.length !== 3) return { lines: ["ERR SYNTAX"] };
  const start = lexer.parseInteger(args[0]);
  const end = lexer.parseInteger(args[1]);
  const priority = lexer.parseInteger(args[2]);
  if (start === undefined || end === undefined || priority === undefined) {
    return { lines: ["ERR ARG"] };
  }
  if (!lexer.validWindow(start, end) || priority < 1 || priority > 5) {
    return { lines: ["ERR RANGE"] };
  }
  const selected = search.filterTasks(context.registry.allTasks(), start, end, priority);
  return { lines: search.renderFilter(selected) };
}

function handleLeaderboard(context, args) {
  if (args.length !== 1) return { lines: ["ERR SYNTAX"] };
  const limit = lexer.parseInteger(args[0]);
  if (limit === undefined) return { lines: ["ERR ARG"] };
  if (!lexer.validLimit(limit)) return { lines: ["ERR RANGE"] };
  return { lines: search.renderLeaderboard(search.leaderboard(context.registry.allTasks(), limit)) };
}

function handleCommand(tokens, context) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") return { ...ops.register(context.registry, context.journal, args), stop: false };
  if (command === "UPDATE") return { ...ops.update(context.registry, context.journal, args), stop: false };
  if (command === "REMOVE") return { ...ops.remove(context.registry, context.journal, args), stop: false };
  if (command === "ROLLBACK") return { ...ops.rollback(context.registry, context.journal, args), stop: false };
  if (command === "FILTER") return { ...handleFilter(context, args), stop: false };
  if (command === "REPORT" && args.length === 0) {
    return { lines: [metrics.renderReport(context.registry)], stop: false };
  }
  if (command === "LEADERBOARD") return { ...handleLeaderboard(context, args), stop: false };
  return { lines: ["ERR SYNTAX"], stop: false };
}

function run(text) {
  const context = { registry: createRegistry(), journal: createJournal() };
  const rawLines = text.split(/\r?\n/);
  for (const rawLine of rawLines) {
    const tokens = lexer.splitLine(rawLine);
    if (tokens.length === 0) continue;
    const result = handleCommand(tokens, context);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) break;
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
