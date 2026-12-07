// Predicate range scanning and deterministic top-K leaderboards.
const { ProtocolError, requireFields, decodeInt, decodeEnum } = require("./lexer");
const { metricValue } = require("./metrics");

const RANK_METRICS = ["remaining", "expenses", "savings", "utilization"];
const ORDERS = ["asc", "desc"];

function scanCandidates(repository, metric, minimum, maximum) {
  const candidates = [];
  for (const plan of repository.allPlans()) {
    const value = metricValue(plan, metric);
    if (minimum !== undefined && value < minimum) continue;
    if (maximum !== undefined && value > maximum) continue;
    candidates.push({ plan, value });
  }
  return candidates;
}

function compareId(left, right) {
  if (left.plan.id < right.plan.id) return -1;
  if (left.plan.id > right.plan.id) return 1;
  return 0;
}

function rankLines(repository, fields) {
  requireFields(fields, ["metric"], ["limit", "order", "min", "max"]);
  const metric = decodeEnum(fields, "metric", RANK_METRICS);
  const limit = decodeInt(fields, "limit", 1, 100, 5);
  const order = "order" in fields ? decodeEnum(fields, "order", ORDERS) : "desc";
  const minimum = "min" in fields ? decodeInt(fields, "min") : undefined;
  const maximum = "max" in fields ? decodeInt(fields, "max") : undefined;
  if (minimum !== undefined && maximum !== undefined && minimum > maximum) {
    throw new ProtocolError("E_ARG", "rank range");
  }
  const candidates = scanCandidates(repository, metric, minimum, maximum);
  candidates.sort((left, right) => {
    const difference = order === "desc" ? right.value - left.value : left.value - right.value;
    return difference !== 0 ? difference : compareId(left, right);
  });
  const selected = candidates.slice(0, limit);
  const lines = [`RANK count=${selected.length} metric=${metric} limit=${limit}`];
  selected.forEach((candidate, index) => {
    lines.push(
      `RANK rank=${index + 1} id=${candidate.plan.id} metric=${metric} value=${candidate.value}`
    );
  });
  return lines;
}

module.exports = { rankLines, RANK_METRICS, ORDERS };
