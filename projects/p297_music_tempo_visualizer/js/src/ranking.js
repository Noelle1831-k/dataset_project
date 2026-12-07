"use strict";

const analytics = require("./analytics");

function build_rows(store) {
    const rows = [];
    for (const tid of store.ids()) {
        const track = store.get(tid);
        const values = track.bpm_values();
        const count = values.length;
        const delta = analytics.delta_total(values);
        let avg = track.base;
        if (count > 0) {
            let total = 0;
            for (const value of values) {
                total += value;
            }
            avg = Math.floor(total / count);
        }
        rows.push({ tid, delta, avg, count });
    }
    return rows;
}

function compare_rows(left, right) {
    if (left.delta !== right.delta) {
        return right.delta - left.delta;
    }
    if (left.avg !== right.avg) {
        return right.avg - left.avg;
    }
    if (left.tid < right.tid) {
        return -1;
    }
    if (left.tid > right.tid) {
        return 1;
    }
    return 0;
}

function rank(store, k) {
    const rows = build_rows(store);
    rows.sort(compare_rows);
    if (k < rows.length) {
        return rows.slice(0, k);
    }
    return rows;
}

function format_rank(store, k) {
    const rows = rank(store, k);
    const lines = ["RANK " + k + " " + rows.length];
    let pos = 1;
    for (const row of rows) {
        lines.push("#" + pos + " " + row.tid + " " + row.delta + " " +
            row.avg + " " + row.count);
        pos += 1;
    }
    return lines.join("\n");
}

function top_id(store, k) {
    const rows = rank(store, k);
    if (rows.length === 0) {
        return null;
    }
    return rows[0].tid;
}

module.exports = { build_rows, compare_rows, rank, format_rank, top_id };
