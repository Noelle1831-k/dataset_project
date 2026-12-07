"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function buildQuery(pairs) {
    const query = { field: null, status: null, min: 0, sort: "score", limit: 10 };
    if (Object.prototype.hasOwnProperty.call(pairs, "field")) {
        if (!domain.validField(pairs.field)) return { code: "FIELD", query: null };
        query.field = pairs.field;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "status")) {
        if (!domain.STATUS_LABELS.includes(pairs.status)) return { code: "STATUS", query: null };
        query.status = pairs.status;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "min")) {
        const value = lexer.parseInteger(pairs.min, 0, 1000000000);
        if (value === null) return { code: "RANGE", query: null };
        query.min = value;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "sort")) {
        if (pairs.sort !== "score" && pairs.sort !== "id") return { code: "ARGS", query: null };
        query.sort = pairs.sort;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "limit")) {
        const value = lexer.parseInteger(pairs.limit, 1, 50);
        if (value === null) return { code: "RANGE", query: null };
        query.limit = value;
    }
    return { code: null, query };
}

function compareId(left, right) {
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
}

function sortRows(rows, mode) {
    const ordered = rows.slice();
    if (mode === "id") return ordered.sort(compareId);
    return ordered.sort((left, right) => {
        if (right.score !== left.score) return right.score - left.score;
        return compareId(left, right);
    });
}

function filterExperiments(registry, query) {
    const candidates = [];
    for (const experiment of registry.all()) {
        if (query.status === null) {
            if (experiment.status === domain.STATUS_REMOVED) continue;
        } else if (domain.statusName(experiment.status) !== query.status) {
            continue;
        }
        if (query.field !== null && experiment.field !== query.field) continue;
        if (experiment.score < query.min) continue;
        candidates.push(experiment);
    }
    const ordered = sortRows(candidates, query.sort);
    return { total: ordered.length, rows: ordered.slice(0, query.limit) };
}

function renderFilter(total, rows) {
    const lines = [`COUNT ${total}`];
    for (const experiment of rows) {
        lines.push(`EXP ${experiment.ident} ${experiment.field} ${experiment.tier} ` +
            `${domain.statusName(experiment.status)} ${experiment.score} ${experiment.samples} ` +
            `${experiment.runs} ${experiment.revision}`);
    }
    return lines;
}

module.exports = { buildQuery, sortRows, filterExperiments, renderFilter };
