"use strict";

// Predicate filtering, deterministic multi-key sorting, and top-K output.

const { BLENDS, BRUSHES, SORTS } = require("./domain");
const { decodeBounded, decodeChoice, splitKeyValue, idCompare } = require("./lexer");

function createSearch(registry) {
  function parseOptions(args) {
    if (args.length > 6) {
      return { options: null, error: "ERR BAD_SYNTAX" };
    }
    const options = {
      brush: null,
      blend: null,
      min: 0,
      max: 10000,
      sort: "opacity_desc",
      limit: 10,
    };
    const seen = new Set();
    for (const token of args) {
      const pair = splitKeyValue(token);
      if (pair === null) {
        return { options: null, error: "ERR BAD_SYNTAX" };
      }
      if (!Object.prototype.hasOwnProperty.call(options, pair.key)
          || seen.has(pair.key)) {
        return { options: null, error: "ERR BAD_KEY" };
      }
      seen.add(pair.key);
      let result;
      if (pair.key === "brush") {
        result = decodeChoice(pair.value, BRUSHES);
      } else if (pair.key === "blend") {
        result = decodeChoice(pair.value, BLENDS);
      } else if (pair.key === "sort") {
        result = decodeChoice(pair.value, SORTS);
      } else if (pair.key === "limit") {
        result = decodeBounded(pair.value, 0, 50);
      } else {
        result = decodeBounded(pair.value, 0, 10000);
      }
      if (result.error) {
        return { options: null, error: result.error };
      }
      options[pair.key] = result.value;
    }
    if (options.min > options.max) {
      return { options: null, error: "ERR BAD_VALUE" };
    }
    return { options, error: null };
  }

  function comparator(mode) {
    return (left, right) => {
      let primary = idCompare(left.ident, right.ident);
      if (mode === "size_asc") {
        primary = left.size - right.size;
      } else if (mode === "opacity_desc") {
        primary = right.opacity - left.opacity;
      } else if (mode === "recent") {
        primary = right.sequence - left.sequence;
      }
      return primary !== 0 ? primary : idCompare(left.ident, right.ident);
    };
  }

  function execute(args) {
    const parsed = parseOptions(args);
    if (parsed.error) {
      return [parsed.error];
    }
    const options = parsed.options;
    const matched = registry.values().filter((row) => {
      const brushOk = options.brush === null || row.brush === options.brush;
      const blendOk = options.blend === null || row.blend === options.blend;
      return brushOk && blendOk
        && row.opacity >= options.min && row.opacity <= options.max;
    });
    matched.sort(comparator(options.sort));
    const shown = matched.slice(0, options.limit);
    const lines = [`FILTER matched=${matched.length} shown=${shown.length}`];
    for (const row of shown) {
      lines.push(`ROW id=${row.ident} brush=${row.brush} size=${row.size} `
        + `opacity=${row.opacity} blend=${row.blend}`);
    }
    return lines;
  }

  return { execute, parseOptions };
}

module.exports = { createSearch };
