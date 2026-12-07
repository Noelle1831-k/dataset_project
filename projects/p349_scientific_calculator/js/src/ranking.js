function rankedPairs(store, limit) {
    const pairs = [];
    for (const entry of store.values()) {
        pairs.push([entry[0], entry[1]]);
    }
    pairs.sort((left, right) => {
        if (right[1] !== left[1]) {
            return right[1] - left[1];
        }
        if (left[0] < right[0]) {
            return -1;
        }
        if (left[0] > right[0]) {
            return 1;
        }
        return 0;
    });
    return pairs.slice(0, limit);
}

function cmdTop(store, limit) {
    const pairs = rankedPairs(store, limit);
    const lines = ["TOP " + pairs.length];
    let position = 1;
    for (const pair of pairs) {
        lines.push("RANK " + position + " " + pair[0] + " " + pair[1]);
        position += 1;
    }
    return lines.join("\n");
}

function topValue(store) {
    const pairs = rankedPairs(store, 1);
    return pairs.length === 0 ? 0 : pairs[0][1];
}

function bottomValue(store) {
    const pairs = rankedPairs(store, store.size());
    return pairs.length === 0 ? 0 : pairs[pairs.length - 1][1];
}

function tieCount(store) {
    const pairs = rankedPairs(store, store.size());
    let ties = 0;
    for (let index = 1; index < pairs.length; index += 1) {
        if (pairs[index][1] === pairs[index - 1][1]) {
            ties += 1;
        }
    }
    return ties;
}

module.exports = { rankedPairs, cmdTop, topValue, bottomValue, tieCount };
