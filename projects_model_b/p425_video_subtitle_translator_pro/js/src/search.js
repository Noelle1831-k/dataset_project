const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

function failure(code) {
  return { ok: false, lines: [`ERR ${code}`] };
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function createSearch(registry) {
  function filterJobs(args) {
    if (lexer.rejectExtra(args, ["lang", "status", "min", "max", "sort", "order", "limit"])) {
      return failure("ARG");
    }
    if (args.lang !== undefined && lexer.parseLang(args.lang) === undefined) {
      return failure("ARG");
    }
    if (args.status !== undefined && !domain.STATUSES.includes(args.status)) {
      return failure("ARG");
    }
    const queryLow = args.min === undefined ? "0" : args.min;
    const queryHigh = args.max === undefined ? "10000" : args.max;
    const low = lexer.parseUint(queryLow, 10000);
    const high = lexer.parseUint(queryHigh, 10000);
    if (low === undefined || high === undefined || low > high) {
      return failure("ARG");
    }
    const sortKey = args.sort === undefined ? "id" : args.sort;
    if (!["id", "quality", "progress", "chars", "score"].includes(sortKey)) {
      return failure("ARG");
    }
    const order = args.order === undefined ? "asc" : args.order;
    if (order !== "asc" && order !== "desc") {
      return failure("ARG");
    }
    const queryLimit = args.limit === undefined ? "100" : args.limit;
    const limit = lexer.parseUint(queryLimit, 100);
    if (limit === undefined) {
      return failure("ARG");
    }
    const selected = registry.values().filter((job) => {
      if (args.lang !== undefined && job.lang !== args.lang) {
        return false;
      }
      if (args.status !== undefined && job.status !== args.status) {
        return false;
      }
      return job.quality >= low && job.quality <= high;
    });
    if (sortKey === "id") {
      selected.sort((left, right) => {
        const compared = compareIds(left, right);
        return order === "desc" ? -compared : compared;
      });
    } else {
      const valueOf = (job) => {
        if (sortKey === "quality") {
          return job.quality;
        }
        if (sortKey === "progress") {
          return job.translated;
        }
        if (sortKey === "chars") {
          return job.chars;
        }
        return domain.scoreOf(job);
      };
      selected.sort((left, right) => {
        const a = valueOf(left);
        const b = valueOf(right);
        if (a !== b) {
          return order === "desc" ? b - a : a - b;
        }
        return compareIds(left, right);
      });
    }
    const shown = selected.slice(0, limit);
    const lines = shown.map((job) => metrics.formatJob(job));
    lines.push(`COUNT matched=${selected.length} shown=${shown.length}`);
    return { ok: true, lines };
  }

  return { filterJobs };
}

module.exports = { createSearch };
