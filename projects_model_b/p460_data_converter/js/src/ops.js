// Stateful conversion operations that mutate registry and journal atomically.
const domain = require("./domain");
const lexer = require("./lexer");

function createOperationEngine(registry, journal) {
  return {
    registry,
    define(identText, formatText, schemaText) {
      const ident = lexer.parseIdent(identText);
      const format = lexer.parseFormat(formatText);
      const columns = domain.parseSchema(schemaText);
      if (ident === null || format === null || columns === null) {
        return { result: "ERR SYNTAX", rows: [] };
      }
      if (registry.get(ident) !== undefined) return { result: "ERR EXISTS", rows: [] };
      const dataset = domain.createDataset(ident, format, columns);
      if (!registry.add(dataset)) return { result: "ERR LIMIT", rows: [] };
      journal.record("create", ident);
      return { result: `OK DEFINE id=${ident} format=${format} cols=${columns.length}`, rows: [] };
    },
    append(identText, valuesText) {
      const ident = lexer.parseIdent(identText);
      const dataset = ident === null ? undefined : registry.get(ident);
      if (dataset === undefined) return { result: "ERR NOT_FOUND", rows: [] };
      if (dataset.rows.length >= domain.MAX_ROWS) return { result: "ERR LIMIT", rows: [] };
      const tokens = valuesText.split("|");
      if (tokens.length !== dataset.columns.length) return { result: "ERR ARG", rows: [] };
      const row = [];
      for (let i = 0; i < tokens.length; i += 1) {
        const cell = domain.canonicalCell(tokens[i], dataset.columns[i].kind);
        if (cell === null) return { result: "ERR TYPE", rows: [] };
        row.push(cell);
      }
      dataset.rows.push(row);
      journal.record("append", ident);
      return { result: `OK APPEND id=${ident} rows=${dataset.rows.length}`, rows: [] };
    },
    convert(sourceText, newText, formatText, specsText) {
      const sourceId = lexer.parseIdent(sourceText);
      const newId = lexer.parseIdent(newText);
      const format = lexer.parseFormat(formatText);
      const source = sourceId === null ? undefined : registry.get(sourceId);
      if (source === undefined) return { result: "ERR NOT_FOUND", rows: [] };
      const existing = registry.get(newId);
      if (format === null || newId === null || existing !== undefined) {
        return { result: existing !== undefined ? "ERR EXISTS" : "ERR SYNTAX", rows: [] };
      }
      const projections = [];
      const seen = new Set();
      const parts = lexer.splitList(specsText);
      for (let i = 0; i < parts.length; i += 1) {
        const fields = parts[i].split(":");
        if (fields.length !== 2) return { result: "ERR SYNTAX", rows: [] };
        const column = source.column(fields[0]);
        const kind = lexer.parseType(fields[1]);
        if (column === undefined) return { result: "ERR NOT_FOUND", rows: [] };
        if (kind === null || seen.has(column.name)) {
          return { result: kind === null ? "ERR TYPE" : "ERR ARG", rows: [] };
        }
        seen.add(column.name);
        projections.push({ column, kind });
      }
      if (projections.length === 0 || projections.length > domain.MAX_COLS) {
        return { result: "ERR ARG", rows: [] };
      }
      const columns = projections.map((p) => domain.createColumn(p.column.name, p.kind));
      const target = domain.createDataset(newId, format, columns);
      for (let r = 0; r < source.rows.length; r += 1) {
        const converted = [];
        for (let p = 0; p < projections.length; p += 1) {
          const sourceIndex = source.columns.findIndex(
            (col) => col.name === projections[p].column.name,
          );
          const cell = domain.convertCell(
            source.rows[r][sourceIndex], projections[p].column.kind, projections[p].kind,
          );
          if (cell === null) return { result: "ERR TYPE", rows: [] };
          converted.push(cell);
        }
        target.rows.push(converted);
      }
      if (!registry.add(target)) return { result: "ERR LIMIT", rows: [] };
      journal.record("create", newId);
      const result = `OK CONVERT id=${newId} source=${sourceId} format=${format} `
        + `rows=${target.rows.length} cols=${projections.length}`;
      return { result, rows: [] };
    },
  };
}

module.exports = { createOperationEngine };
