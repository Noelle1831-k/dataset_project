// Integer rollups and canonical REPORT text rendering.
const { intField, parseKeyValues, rejectExtra } = require("./lexer");
const { createSearch } = require("./search");

function evaluateMetrics() {
  const search = createSearch();

  function meanFloor(values) {
    let total = 0;
    for (const value of values) {
      total += value;
    }
    return values.length > 0 ? Math.floor(total / values.length) : 0;
  }

  function summaryLine(state) {
    const values = state.finds.map((item) => item.value);
    const best = state.runs.length > 0 ? Math.max(...state.runs.map((item) => item.score)) : 0;
    const maximum = values.length > 0 ? Math.max(...values) : 0;
    return `METRICS finds=${values.length} collected=${search.collectedCount(state.finds)} mean_value=${meanFloor(values)} max_value=${maximum} runs=${state.runs.length} best=${best}`;
  }

  function stateLine(state) {
    return `STATE turn=${state.turn} status=${state.status} site=${state.site} depth=${state.depth} oxygen=${state.oxygen} capacity=${state.capacity} cargo_count=${state.cargoCount} cargo_weight=${state.cargoWeight} cargo_value=${state.cargoValue} finds=${state.finds.length} runs=${state.runs.length}`;
  }

  function renderReport(engine, tokens) {
    if (!engine.state.initialized) {
      return ["ERR INIT"];
    }
    const parsed = parseKeyValues(tokens);
    if (!parsed.ok) {
      return [`ERR ARG ${parsed.bad}`];
    }
    const extra = rejectExtra(parsed.fields, ["min_value", "top"]);
    if (extra !== null) {
      return [`ERR ARG ${extra}`];
    }
    const minValue = intField(parsed.fields, "min_value", 0, 0, 1000000000);
    const limit = intField(parsed.fields, "top", 3, 1, 10);
    if (minValue === null || limit === null) {
      return ["ERR ARG report"];
    }
    const state = engine.state;
    const lines = [stateLine(state), summaryLine(state)];
    for (const item of search.topArtifacts(state.finds, minValue, limit)) {
      lines.push(`ARTIFACT id=${item.id} type=${item.type} site=${item.site} weight=${item.weight} value=${item.value} collected=${item.collected ? 1 : 0}`);
    }
    let rank = 1;
    for (const run of search.topRuns(state.runs, limit)) {
      lines.push(`RANK rank=${rank} run=${run.run} score=${run.score}`);
      rank += 1;
    }
    lines.push("END");
    return lines;
  }

  return { meanFloor, summaryLine, stateLine, renderReport };
}

module.exports = { evaluateMetrics };
