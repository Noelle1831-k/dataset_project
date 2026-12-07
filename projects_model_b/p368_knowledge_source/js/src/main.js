"use strict";

const fs = require("fs");
const { DomainError, FIELDS, checkText, coverageBp } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { searchSources } = require("./search");
const { formatSource, buildReport } = require("./metrics");
const { LexError, parseLine, decodeInt, decodeId, requireKeys, optionalKeys } = require("./lexer");

const SORTS = ["id", "title", "category", "pages", "quality"];
const SEARCH_KEYS = ["category", "min_quality", "max_pages", "sort", "order", "limit"];

function fail(code) {
  return { lines: [`ERR ${code}`], stop: false };
}

function handle(text, engine) {
  const parsed = parseLine(text);
  if (parsed.error !== null) {
    return fail(parsed.error);
  }
  if (!parsed.verb) {
    return { lines: [], stop: false };
  }
  if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
    if (Object.keys(parsed.fields).length > 0) {
      return fail("ARG");
    }
    return { lines: [], stop: true };
  }
  try {
    const fields = parsed.fields;
    if (parsed.verb === "REGISTER") {
      const [rawId, title, category, rawPages, rawQuality] = requireKeys(
        fields, ["id", "title", "category", "pages", "quality"]
      );
      const id = decodeId(rawId);
      const pages = decodeInt(rawPages, 1, 100000);
      const quality = decodeInt(rawQuality, 0, 1000);
      const version = engine.register(id, title, category, pages, quality);
      return { lines: [`OK id=${id} version=${version}`], stop: false };
    }
    if (parsed.verb === "UPDATE") {
      const [rawId, field, value] = requireKeys(fields, ["id", "field", "value"]);
      const id = decodeId(rawId);
      const version = engine.update(id, field.toLowerCase(), value, decodeInt);
      return { lines: [`OK id=${id} version=${version}`], stop: false };
    }
    if (parsed.verb === "REMOVE") {
      const [rawId] = requireKeys(fields, ["id"]);
      const id = decodeId(rawId);
      const version = engine.remove(id);
      return { lines: [`OK id=${id} version=${version}`], stop: false };
    }
    if (parsed.verb === "HIGHLIGHT") {
      const [rawId, rawStart, rawEnd] = requireKeys(fields, ["id", "start", "end"]);
      const id = decodeId(rawId);
      const start = decodeInt(rawStart, 0, 100000);
      const end = decodeInt(rawEnd, 0, 100000);
      const result = engine.highlight(id, start, end);
      const source = result.source;
      return {
        lines: [`OK id=${source.id} highlights=${source.spans.length} coverage_bp=${coverageBp(source.spans, source.pages)}`],
        stop: false,
      };
    }
    if (parsed.verb === "SEARCH") {
      optionalKeys(fields, SEARCH_KEYS);
      const filters = {};
      if (fields.category !== undefined) {
        filters.category = checkText(fields.category, "category");
      }
      if (fields.min_quality !== undefined) {
        filters.minQuality = decodeInt(fields.min_quality, 0, 1000);
      }
      if (fields.max_pages !== undefined) {
        filters.maxPages = decodeInt(fields.max_pages, 1, 100000);
      }
      const sortField = (fields.sort || "id").toLowerCase();
      const order = (fields.order || "asc").toLowerCase();
      if (!SORTS.includes(sortField) || !["asc", "desc"].includes(order)) {
        throw new LexError("ARG");
      }
      const limit = fields.limit !== undefined ? decodeInt(fields.limit, 1, 1000) : null;
      const found = searchSources(engine.registry.all(), filters, sortField, order, limit);
      return { lines: [`OK search=${found.length}`].concat(found.map(formatSource)), stop: false };
    }
    if (parsed.verb === "REPORT") {
      requireKeys(fields, []);
      return { lines: buildReport(engine.registry.all(), engine.registry.version), stop: false };
    }
    if (parsed.verb === "ROLLBACK") {
      const [rawSteps] = requireKeys(fields, ["steps"]);
      const steps = decodeInt(rawSteps, 1, 100000);
      const result = engine.rollback(steps);
      return { lines: [`OK rollback=${steps} version=${result.version} records=${result.count}`], stop: false };
    }
    return fail("SYNTAX");
  } catch (error) {
    return fail(error.code || "SYNTAX");
  }
}

function main() {
  const engine = createEngine(createRegistry(), createJournal());
  const data = fs.readFileSync(0, "utf8");
  for (const line of data.split(/\r?\n/)) {
    const result = handle(line, engine);
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
}

main();
