const parser = require("./parser");

function meanValue(total, count) {
    if (count === 0) {
        return 0;
    }
    return parser.truncDiv(total, count);
}

function cmdStats(store) {
    const count = store.size();
    if (count === 0) {
        return "ERR EMPTY";
    }
    const total = store.total();
    const minimum = store.minimum();
    const maximum = store.maximum();
    const mean = meanValue(total, count);
    return "STATS count=" + count + " sum=" + total + " min=" + minimum + " max=" + maximum + " mean=" + mean;
}

function orderedValues(store) {
    const pairs = store.values();
    pairs.sort((left, right) => left[1] - right[1]);
    return pairs;
}

function spread(store) {
    if (store.size() === 0) {
        return 0;
    }
    return store.maximum() - store.minimum();
}

function positiveCount(store) {
    let count = 0;
    for (const entry of store.values()) {
        if (entry[1] > 0) {
            count += 1;
        }
    }
    return count;
}

function summaryLine(store) {
    if (store.size() === 0) {
        return "empty";
    }
    return "n=" + store.size() + " positive=" + positiveCount(store) + " spread=" + spread(store);
}

module.exports = { meanValue, cmdStats, orderedValues, spread, positiveCount, summaryLine };
