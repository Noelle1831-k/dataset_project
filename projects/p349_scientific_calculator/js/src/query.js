function cmdGet(store, name) {
    if (!store.contains(name)) {
        return "ERR UNKNOWN";
    }
    return "VALUE " + name + " " + store.get(name);
}

function findValue(store, name) {
    if (!store.contains(name)) {
        return undefined;
    }
    return store.get(name);
}

function listPairs(store) {
    const pairs = [];
    for (const entry of store.values()) {
        pairs.push([entry[0], entry[1]]);
    }
    return pairs;
}

function selectRange(store, low, high) {
    const selected = [];
    for (const entry of store.values()) {
        if (entry[1] >= low && entry[1] <= high) {
            selected.push([entry[0], entry[1]]);
        }
    }
    return selected;
}

function nameCount(store) {
    return store.size();
}

function lookupPair(store, name) {
    if (!store.contains(name)) {
        return null;
    }
    return [name, store.get(name)];
}

module.exports = { cmdGet, findValue, listPairs, selectRange, nameCount, lookupPair };
