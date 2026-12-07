"use strict";

const { LexError, decodeInt } = require("./lexer");
const { computeStats, formatFilterRow, formatRankRow, metricValue } = require("./metrics");

function evaluateRegistry(registry) {
    const rows = [];
    for (const dataset of registry.all()) {
        rows.push({ dataset, stats: computeStats(dataset) });
    }
    return rows;
}

function filterDatasets(registry, args) {
    const allowed = ["min_score", "max_score", "limit"];
    for (const key of Object.keys(args)) {
        if (!allowed.includes(key)) throw new LexError("SYNTAX");
    }
    if (!Object.prototype.hasOwnProperty.call(args, "min_score")) {
        throw new LexError("BAD_ARG");
    }
    const minimum = decodeInt(args.min_score, 0, 10000);
    const maximum = decodeInt(args.max_score || "10000", 0, 10000);
    const limit = decodeInt(args.limit || "10", 1, 64);
    if (minimum > maximum) throw new LexError("BAD_ARG");
    const rows = evaluateRegistry(registry).filter(({ stats }) => {
        return minimum <= stats.maxScore && stats.maxScore <= maximum;
    });
    rows.sort((left, right) => {
        const delta = right.stats.maxScore - left.stats.maxScore;
        if (delta !== 0) return delta;
        if (left.dataset.ident < right.dataset.ident) return -1;
        return left.dataset.ident > right.dataset.ident ? 1 : 0;
    });
    const lines = rows.slice(0, limit).map(({ dataset, stats }) => formatFilterRow(dataset, stats));
    lines.push(`FILTER count=${rows.length}`);
    return lines;
}

function rankDatasets(registry, args) {
    const allowed = ["k", "by"];
    for (const key of Object.keys(args)) {
        if (!allowed.includes(key)) throw new LexError("SYNTAX");
    }
    const k = decodeInt(args.k || "5", 1, 64);
    const mode = args.by || "max";
    if (!["max", "rate", "anomalies"].includes(mode)) throw new LexError("BAD_ARG");
    const rows = evaluateRegistry(registry);
    rows.sort((left, right) => {
        const delta = metricValue(right.stats, mode) - metricValue(left.stats, mode);
        if (delta !== 0) return delta;
        if (left.dataset.ident < right.dataset.ident) return -1;
        return left.dataset.ident > right.dataset.ident ? 1 : 0;
    });
    const lines = rows.slice(0, k).map(({ dataset, stats }, index) => {
        return formatRankRow(index + 1, dataset, stats, mode);
    });
    lines.push(`RANK count=${rows.length}`);
    return lines;
}

module.exports = { evaluateRegistry, filterDatasets, rankDatasets };
