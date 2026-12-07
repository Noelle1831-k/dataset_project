"use strict";

const fs = require("fs");
const { onlyKeys, parseInteger, parseLine, required } = require("./lexer");
const { renderInspect, renderSummary, summarize } = require("./metrics");
const { createOperations } = require("./ops");
const { filterIssues, rankFiles } = require("./search");
const { getIssue } = require("./registry");

function handleReport(engine, args) {
  onlyKeys(args, ["mode", "top", "issue"]);
  const mode = required(args, "mode");
  if (mode === "summary") {
    if ("top" in args || "issue" in args) throw new Error("ARG");
    console.log(renderSummary(summarize(engine.registry, engine.journal.revision)));
  } else if (mode === "leaderboard") {
    if ("issue" in args) throw new Error("ARG");
    const top = parseInteger(args.top === undefined ? "5" : args.top, 1, 100);
    const rows = rankFiles(engine.registry, top);
    rows.forEach((row, index) => console.log(`RANK ${index + 1} file=${row.fileId} open=${row.open} risk=${row.risk}`));
    console.log(`END RANKS=${rows.length}`);
  } else if (mode === "inspect") {
    if ("top" in args) throw new Error("ARG");
    console.log(renderInspect(getIssue(engine.registry, required(args, "issue"))));
  } else {
    throw new Error("ARG");
  }
}

function dispatch(engine, command, args) {
  let lines;
  if (command === "REGISTER") lines = engine.register(args);
  else if (command === "RAISE") lines = engine.raiseIssue(args);
  else if (command === "AMEND") lines = engine.amend(args);
  else if (command === "REMOVE") lines = engine.remove(args);
  else if (command === "ROLLBACK") lines = engine.rollback(args);
  else if (command === "FILTER") {
    const found = filterIssues(engine.registry, args);
    for (const record of found) console.log(`FIND issue=${record.id} file=${record.fileId} rule=${record.rule} severity=${record.severity} line=${record.line}`);
    console.log(`END FIND count=${found.length}`);
    return;
  } else if (command === "REPORT") {
    handleReport(engine, args);
    return;
  } else {
    console.log("ERR COMMAND");
    return;
  }
  for (const line of lines) console.log(line);
}

function run(input) {
  const engine = createOperations();
  const rows = (input === undefined ? fs.readFileSync(0, "utf8") : input).split("\n");
  let index = 0;
  while (index < rows.length) {
    const line = rows[index].trim();
    index += 1;
    if (line === "") continue;
    try {
      const parsed = parseLine(line);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.args).length > 0) { console.log("ERR ARG"); continue; }
        break;
      }
      dispatch(engine, parsed.command, parsed.args);
    } catch (error) {
      console.log(`ERR ${error && error.message ? error.message : "INTERNAL"}`);
    }
  }
  return 0;
}

if (require.main === module) process.exitCode = run();

module.exports = { run, dispatch, handleReport };
