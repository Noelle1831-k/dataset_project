// Integer-only statistical rollups and canonical output formatters.
function evaluateMetrics(registry) {
  function mean(values) {
    if (values.length === 0) {
      return 0;
    }
    let total = 0;
    for (const value of values) {
      total += value;
    }
    return Math.floor(total / values.length);
  }

  function median(values) {
    if (values.length === 0) {
      return 0;
    }
    const ordered = values.slice().sort((left, right) => left - right);
    const mid = Math.floor(ordered.length / 2);
    if (ordered.length % 2 === 1) {
      return ordered[mid];
    }
    return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
  }

  function maximum(values) {
    if (values.length === 0) {
      return 0;
    }
    let best = values[0];
    for (const value of values.slice(1)) {
      if (value > best) {
        best = value;
      }
    }
    return best;
  }

  function percentile(values, pct) {
    if (values.length === 0) {
      return 0;
    }
    const bounded = Math.min(100, Math.max(0, pct));
    const ordered = values.slice().sort((left, right) => left - right);
    let rank = Math.floor((bounded * ordered.length + 99) / 100);
    rank = Math.max(1, Math.min(ordered.length, rank));
    return ordered[rank - 1];
  }

  function spread(values) {
    if (values.length === 0) {
      return 0;
    }
    return maximum(values) - values.slice().sort((left, right) => left - right)[0];
  }

  function summary() {
    const values = registry.disciplineValues();
    return { mean: mean(values), median: median(values), max: maximum(values), spread: spread(values) };
  }

  function renderStats(match, journal) {
    const bundle = summary();
    const top = registry.top();
    const prefix = `STATS flags=${match.flags} fouls=${match.fouls} cards=${match.cards} `;
    return prefix + `goals=${match.goals} alerts=${match.alerts} mean=${bundle.mean} ` +
      `median=${bundle.median} max=${bundle.max} top=${top === null ? "-" : top}`;
  }

  function renderQuery(hits, field, value) {
    return `QUERY ${hits} ${field}=${value}`;
  }

  return { mean, median, maximum, percentile, spread, summary, renderStats, renderQuery };
}

module.exports = { evaluateMetrics };
