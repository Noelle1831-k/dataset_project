"use strict";

function inRange(row, low, high) {
    return row.y >= low && row.y <= high;
}

function queryRange(store, low, high) {
    const matches = store.allRows().filter((row) => inRange(row, low, high));
    matches.sort((left, right) => left.id - right.id);
    return matches;
}

function idText(rows) {
    const values = [];
    for (const row of rows) {
        values.push(String(row.id));
    }
    return values;
}

function queryReply(rows) {
    const ids = idText(rows).join(" ");
    return `OK n=${rows.length} ids=${ids}`;
}

function rowIds(rows) {
    return rows.map((row) => row.id);
}

module.exports = { inRange, queryRange, idText, queryReply, rowIds };
