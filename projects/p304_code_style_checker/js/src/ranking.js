const analytics = require("./analytics");
const query = require("./query");

function sortRows(rows) {
    rows.sort((left, right) => {
        if (right[1] !== left[1]) {
            return right[1] - left[1];
        }
        if (left[0] < right[0]) {
            return -1;
        }
        return left[0] > right[0] ? 1 : 0;
    });
    return rows;
}

function ranked(store, langFilter, minScore) {
    const rows = [];
    for (const record of query.select(store, langFilter)) {
        const [score, grade, issues] = analytics.evaluate(record);
        if (score < minScore) {
            continue;
        }
        rows.push([record.fileId, score, grade, issues]);
    }
    return sortRows(rows);
}

function rankLines(store, langFilter, limit, minScore) {
    const rows = ranked(store, langFilter, minScore);
    const returned = rows.slice(0, limit);
    const lines = ["RANK " + returned.length];
    for (const row of returned) {
        lines.push(`ITEM ${row[0]} ${row[1]} ${row[2]}`);
    }
    return lines;
}

module.exports = { sortRows, ranked, rankLines };
