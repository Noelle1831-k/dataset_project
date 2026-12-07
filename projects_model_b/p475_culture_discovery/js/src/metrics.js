"use strict";
const { LANDMARK_THRESHOLD, itemLine } = require("./domain");
const { LexError, checkKeys } = require("./lexer");

const REPORT_KEYS = new Set(["group"]);

function integerMean(values) {
    let total = 0;
    for (const value of values) {
        total += value;
    }
    return Math.floor(total / values.length);
}

function median(values) {
    const ordered = values.slice().sort((left, right) => left - right);
    const size = ordered.length;
    const middle = Math.floor(size / 2);
    if (size % 2 === 1) {
        return ordered[middle];
    }
    return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function nearestRankP90(values) {
    const ordered = values.slice().sort((left, right) => left - right);
    const rank = Math.floor((90 * ordered.length + 99) / 100) - 1;
    if (rank < 0) {
        return ordered[0];
    }
    return ordered[Math.min(rank, ordered.length - 1)];
}

function renderSearch(matched, rows) {
    const lines = [`SEARCH matched=${matched} shown=${rows.length}`];
    for (const item of rows) {
        lines.push(itemLine(item));
    }
    return lines;
}

function buildReport(registry, fields) {
    try {
        checkKeys(fields, REPORT_KEYS);
        const group = fields.group === undefined ? "region" : fields.group;
        if (group !== "region" && group !== "medium") {
            throw new LexError("group");
        }
        const buckets = Object.create(null);
        let alerts = 0;
        for (const item of registry.allItems()) {
            if (item.score >= LANDMARK_THRESHOLD) {
                alerts += 1;
            }
            const key = group === "region" ? item.region : item.medium;
            if (buckets[key] === undefined) {
                buckets[key] = [];
            }
            buckets[key].push(item);
        }
        const keys = Object.keys(buckets).sort();
        const lines = [`REPORT group=${group} groups=${keys.length} alerts=${alerts}`];
        for (const key of keys) {
            const bucket = buckets[key];
            const scores = bucket.map((item) => item.score);
            let top = bucket[0];
            for (const item of bucket) {
                if (item.score > top.score || (item.score === top.score && item.ident < top.ident)) {
                    top = item;
                }
            }
            lines.push(
                `GROUP key=${key} count=${bucket.length} mean=${integerMean(scores)} ` +
                `median=${median(scores)} p90=${nearestRankP90(scores)} top=${top.ident}`
            );
        }
        return { ok: true, lines };
    } catch (error) {
        if (error instanceof LexError) {
            return { ok: false, lines: [] };
        }
        throw error;
    }
}

module.exports = { integerMean, median, nearestRankP90, renderSearch, buildReport };
