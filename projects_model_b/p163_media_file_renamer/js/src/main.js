"use strict";
// Table-driven command router and synchronous stdin-to-stdout loop.
const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations, shape } = require("./ops");

const SORTS = ["id", "name", "size", "kind"];
const ORDERS = ["asc", "desc"];

function createApp() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);

  function filterRecords(fields) {
    let code = shape(fields, [], ["kind", "min", "max", "folder", "sort", "order", "limit"]);
    if (code) return { lines: [], error: code };
    let kind = fields.kind === undefined ? "all" : fields.kind;
    if (kind !== "all") {
      const parsed = lexer.parseEnum(kind, lexer.KINDS);
      if (parsed.error) return { lines: [], error: parsed.error };
      kind = parsed.value;
    }
    let folder = fields.folder === undefined ? "all" : fields.folder;
    if (folder !== "all") {
      const parsed = lexer.parseFolder(folder);
      if (parsed.error) return { lines: [], error: parsed.error };
      folder = parsed.value;
    }
    let minimum = 0;
    if (fields.min !== undefined) {
      const parsed = lexer.parseSize(fields.min);
      if (parsed.error) return { lines: [], error: parsed.error };
      minimum = parsed.value;
    }
    let maximum = lexer.MAX_SIZE;
    if (fields.max !== undefined) {
      const parsed = lexer.parseSize(fields.max);
      if (parsed.error) return { lines: [], error: parsed.error };
      maximum = parsed.value;
    }
    if (minimum > maximum) return { lines: [], error: "VALUE" };
    const sortKey = fields.sort === undefined ? "id" : fields.sort;
    if (!SORTS.includes(sortKey)) return { lines: [], error: "VALUE" };
    const order = fields.order === undefined ? "asc" : fields.order;
    if (!ORDERS.includes(order)) return { lines: [], error: "VALUE" };
    let limit = 20;
    if (fields.limit !== undefined) {
      const parsed = lexer.parseNumberToken(fields.limit, 0, 1000);
      if (parsed.error) return { lines: [], error: parsed.error };
      limit = parsed.value;
    }
    const result = search.scan(registry.allRecords(), kind, minimum, maximum,
      folder, sortKey, order, limit);
    return { lines: search.renderResult(result.rows, result.total), error: null };
  }

  function report(fields) {
    const code = shape(fields, ["by"]);
    if (code) return { lines: [], error: code };
    if (!["kind", "folder"].includes(fields.by)) {
      return { lines: [], error: "VALUE" };
    }
    const groups = metrics.groupValues(registry.allRecords(), fields.by);
    const lines = [];
    let files = 0;
    let total = 0;
    for (const group of groups) {
      lines.push(metrics.formatGroup(group.key, group.values));
      files += group.values.length;
      total += group.values.reduce((accumulator, value) => accumulator + value, 0);
    }
    lines.push(`OK REPORT groups=${groups.length} files=${files} total=${total}`);
    return { lines, error: null };
  }

  function execute(raw) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) return { lines: [], stop: false };
    const command = tokens[0];
    if (command === "EXIT" || command === "QUIT") {
      return { lines: [], stop: true };
    }
    const table = {
      REGISTER: engine.register,
      UPDATE: engine.update,
      RENAME: engine.rename,
      REMOVE: engine.remove,
      FILTER: filterRecords,
      REPORT: report,
      ROLLBACK: engine.rollback
    };
    const handler = table[command];
    if (!handler) return { lines: ["ERR CMD"], stop: false };
    const parsed = lexer.parseFields(tokens.slice(1));
    if (parsed.error) return { lines: ["ERR " + parsed.error], stop: false };
    const result = handler(parsed.fields);
    if (result.error) return { lines: ["ERR " + result.error], stop: false };
    return { lines: result.lines, stop: false };
  }

  return { execute };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const app = createApp();
  const rows = input.split(/\r?\n/);
  const output = [];
  let index = 0;
  while (index < rows.length) {
    const result = app.execute(rows[index]);
    index += 1;
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) break;
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
