function matchesLanguage(record, langFilter) {
    if (langFilter === "*") {
        return true;
    }
    return record.lang === langFilter;
}

function select(store, langFilter) {
    const rows = [];
    for (const record of store.values()) {
        if (!matchesLanguage(record, langFilter)) {
            continue;
        }
        rows.push(record);
    }
    return rows;
}

function countByLanguage(store) {
    const counts = {};
    for (const record of store.values()) {
        if (record.lang in counts) {
            counts[record.lang] += 1;
        } else {
            counts[record.lang] = 1;
        }
    }
    return counts;
}

function highestLoc(store, langFilter) {
    let best = null;
    for (const record of select(store, langFilter)) {
        if (best === null || record.loc > best.loc) {
            best = record;
        } else if (record.loc === best.loc && record.fileId < best.fileId) {
            best = record;
        }
    }
    return best;
}

function anyFlagged(store, langFilter, evaluator) {
    for (const record of select(store, langFilter)) {
        const issues = evaluator(record)[2];
        if (issues > 0) {
            return true;
        }
    }
    return false;
}

module.exports = { matchesLanguage, select, countByLanguage, highestLoc, anyFlagged };
