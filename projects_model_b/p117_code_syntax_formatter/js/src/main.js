"use strict";

const fs = require("fs");
const {
  ProtocolError, GRADES, parseLine, requireKeys,
  parseInteger, parseId, parseLang, parseCode,
} = require("./lexer");
const { createOperationEngine, parseSteps } = require("./ops");
const { renderFormat } = require("./metrics");

function handle(command, params, engine) {
  if (command === "EXIT" || command === "QUIT") {
    requireKeys(params, []);
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    requireKeys(params, ["id", "lang", "indent", "code"], ["id", "lang", "indent", "code"]);
    const record = engine.register(
      parseId(params.id), parseLang(params.lang),
      parseInteger(params.indent, 2, 8), parseCode(params.code),
    );
    return {
      lines: [`OK REGISTER id=${record.ident} lang=${record.lang} indent=${record.indent} rev=${record.revision}`],
      stop: false,
    };
  }
  if (command === "UPDATE") {
    requireKeys(params, ["id", "code", "indent"], ["id"]);
    if (!("code" in params) && !("indent" in params)) throw new ProtocolError("ARG");
    const code = "code" in params ? parseCode(params.code) : null;
    const indent = "indent" in params ? parseInteger(params.indent, 2, 8) : null;
    const record = engine.update(parseId(params.id), code, indent);
    return { lines: [`OK UPDATE id=${record.ident} rev=${record.revision}`], stop: false };
  }
  if (command === "FORMAT") {
    requireKeys(params, ["id"], ["id"]);
    const result = engine.formatDocument(parseId(params.id));
    return { lines: renderFormat(result.record, result.rendered), stop: false };
  }
  if (command === "REMOVE") {
    requireKeys(params, ["id"], ["id"]);
    const record = engine.remove(parseId(params.id));
    return { lines: [`OK REMOVE id=${record.ident} rev=${record.revision}`], stop: false };
  }
  if (command === "ROLLBACK") {
    requireKeys(params, ["id", "steps"], ["id"]);
    const steps = "steps" in params ? parseSteps(params.steps) : 1;
    const result = engine.rollback(parseId(params.id), steps);
    return {
      lines: [`OK ROLLBACK id=${result.record.ident} rev=${result.record.revision} steps=${result.steps}`],
      stop: false,
    };
  }
  if (command === "LEADERBOARD") {
    requireKeys(params, ["limit", "lang", "grade"]);
    const limit = "limit" in params ? parseInteger(params.limit, 1, 10) : 3;
    const lang = "lang" in params ? parseLang(params.lang) : undefined;
    const grade = "grade" in params ? params.grade.toUpperCase() : undefined;
    if (grade !== undefined && !GRADES.includes(grade)) throw new ProtocolError("ARG");
    return { lines: engine.leaderboard(limit, lang, grade), stop: false };
  }
  throw new ProtocolError("UNKNOWN_CMD");
}

function run(inputLines) {
  const engine = createOperationEngine();
  const output = [];
  for (const rawLine of inputLines) {
    if (!rawLine.trim()) continue;
    let result;
    try {
      const parsed = parseLine(rawLine);
      result = handle(parsed.command, parsed.params, engine);
    } catch (error) {
      const code = error instanceof ProtocolError ? error.code : "ARG";
      output.push("ERR " + code);
      continue;
    }
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input.split(/\r?\n/));
  return 0;
}

module.exports = { handle, run, main };

if (require.main === module) main();
