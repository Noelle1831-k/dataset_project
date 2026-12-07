// Command table router and stdin -> stdout line-protocol loop.
const fs = require("fs");

const lexer = require("./lexer");
const domain = require("./domain");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function buildEngine() {
  const repo = registry.createRegistry();
  const log = journal.createJournal(domain.JOURNAL_LIMIT);
  return { repo, log, engine: ops.createOps(repo, log) };
}

function dispatch(verb, args, repo, engine) {
  if (verb === "REGISTER") {
    return engine.register(lexer.decodeKv(args));
  }
  if (verb === "UPDATE") {
    return engine.update(lexer.decodeKv(args));
  }
  if (verb === "REMOVE") {
    return engine.remove(lexer.decodeKv(args));
  }
  if (verb === "ROLLBACK") {
    return engine.rollback(lexer.decodeKv(args));
  }
  if (verb === "CORRELATE") {
    if (args.length !== 2) {
      throw lexer.makeError("SYNTAX", "correlate");
    }
    const left = lexer.parseVar(args[0]);
    const right = lexer.parseVar(args[1]);
    if (left === right) {
      throw lexer.makeError("ARG", "same_var");
    }
    const entry = search.correlate(repo, left, right);
    entry.dir = ops.summarize(entry.rBp).dir;
    return [metrics.formatCorrelate(entry)];
  }
  if (verb === "RANK") {
    const kv = lexer.decodeKv(args);
    const keys = Object.keys(kv);
    let depth = 3;
    if (keys.indexOf("k") >= 0) {
      depth = lexer.parsePositive(kv.k, 1, domain.MAX_K, "K_RANGE");
      if (keys.length !== 1) {
        throw lexer.makeError("ARG", "rank");
      }
    } else if (keys.length > 0) {
      throw lexer.makeError("ARG", "rank");
    }
    const ranked = search.rankPairs(repo, depth);
    const lines = ["OK RANK pairs=" + ranked.length];
    ranked.forEach((entry, offset) => {
      lines.push(metrics.formatPair(offset + 1, entry));
    });
    return lines;
  }
  if (verb === "REPORT") {
    const kv = lexer.decodeKv(args);
    const keys = Object.keys(kv);
    if (keys.length !== 1 || keys[0] !== "var") {
      throw lexer.makeError("ARG", "report");
    }
    const varName = lexer.parseVar(kv.var);
    const series = [];
    for (const row of repo.rows()) {
      if (Object.prototype.hasOwnProperty.call(row.values, varName)) {
        series.push(row.values[varName]);
      }
    }
    if (series.length === 0) {
      throw lexer.makeError("NO_VAR", varName);
    }
    return [metrics.formatReport(varName, metrics.describe(series))];
  }
  throw lexer.makeError("UNKNOWN", verb);
}

function run(text, write) {
  const parts = buildEngine();
  let lineNumber = 0;
  const rawLines = text.split("\n");
  while (lineNumber < rawLines.length) {
    const tokens = lexer.splitLine(rawLines[lineNumber]);
    lineNumber += 1;
    if (tokens.length === 0) {
      continue;
    }
    const command = lexer.splitCommand(tokens);
    if (command.verb === "EXIT" || command.verb === "QUIT") {
      break;
    }
    if (tokens.length > lexer.MAX_TOKENS) {
      write(metrics.formatError("SYNTAX") + "\n");
      continue;
    }
    let lines = [];
    try {
      lines = dispatch(command.verb, command.args, parts.repo, parts.engine);
    } catch (err) {
      const code = err && err.code ? err.code : "UNKNOWN";
      lines = [metrics.formatError(code)];
    }
    for (const line of lines) {
      write(line + "\n");
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const write = (chunk) => process.stdout.write(chunk);
  return run(text, write);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { buildEngine, dispatch, run, main };
