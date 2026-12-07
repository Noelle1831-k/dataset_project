"use strict";

const fs = require("fs");
const { receiptLine } = require("./domain");
const { createJournal } = require("./journal");
const { checkFields, tokenize, InputError } = require("./lexer");
const { evaluateMetrics } = require("./metrics");
const { createOps } = require("./ops");
const { createRegistry } = require("./registry");
const { filterReceipts } = require("./search");

function route(command, fields, ops, registry) {
  switch (command) {
    case "REGISTER": return [ops.register(fields)];
    case "UPDATE": return [ops.update(fields)];
    case "REMOVE": return [ops.remove(fields)];
    case "ROLLBACK": return [ops.rollback(fields)];
    case "INSPECT": return [receiptLine(ops.inspect(fields))];
    case "FILTER": {
      const rows = filterReceipts(registry.values(), fields);
      return rows.length === 0 ? ["EMPTY"] : rows.map((row) => receiptLine(row));
    }
    case "REPORT":
      checkFields(fields, [], []);
      return evaluateMetrics(registry.values());
    default:
      throw new InputError("UNKNOWN");
  }
}

function handleLine(raw, state) {
  const line = raw.trim();
  if (line.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const marker = line.search(/\s/);
  const command = (marker < 0 ? line : line.slice(0, marker)).toUpperCase();
  const tail = marker < 0 ? "" : line.slice(marker + 1);
  try {
    const fields = tokenize(tail);
    if (["EXIT", "QUIT", "EOF"].includes(command)) {
      if (Object.keys(fields).length > 0) {
        throw new InputError("BAD_ARG");
      }
      return { ok: true, lines: [], stop: true };
    }
    return { ok: true, lines: route(command, fields, state.ops, state.registry), stop: false };
  } catch (error) {
    const code = error instanceof InputError ? error.code : "INTERNAL";
    return { ok: false, lines: ["ERR " + code], stop: false };
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  const state = { registry, journal, ops };
  const output = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const result = handleLine(line, state);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
