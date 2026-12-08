// Integer statistics and one-line report rendering.
const domain = require("./domain");
const lexer = require("./lexer");

function computeMedian(values) {
  return values[Math.floor((values.length - 1) / 2)];
}

function computeP90(values) {
  const n = values.length;
  const index = Math.floor((90 * n + 99) / 100) - 1;
  return values[Math.max(0, index)];
}

function reportColumn(registry, ident, columnName) {
  const dataset = registry.get(ident);
  if (dataset === undefined) return "ERR NOT_FOUND";
  const column = dataset.column(columnName);
  if (column === undefined) return "ERR NOT_FOUND";
  if (column.kind !== domain.INT) return "ERR TYPE";
  if (dataset.rows.length === 0) return "ERR EMPTY";
  const index = dataset.columns.findIndex((col) => col.name === column.name);
  const values = dataset.rows.map((row) => Number(row[index]));
  values.sort((a, b) => a - b);
  let total = 0;
  for (let i = 0; i < values.length; i += 1) total += values[i];
  const mean = lexer.truncDiv(total, values.length);
  return `STAT id=${ident} col=${columnName} count=${values.length} sum=${total} `
    + `min=${values[0]} max=${values[values.length - 1]} mean=${mean} `
    + `median=${computeMedian(values)} p90=${computeP90(values)}`;
}

module.exports = { computeMedian, computeP90, reportColumn };
