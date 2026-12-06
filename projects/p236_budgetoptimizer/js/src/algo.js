"use strict";
// Algorithmic helpers: rank, greedy cut, aggregation and stats.

function byValueThenId(a, b) {
    if (a.cents !== b.cents) {
        return b.cents - a.cents;
    }
    if (a.id < b.id) {
        return -1;
    }
    return a.id > b.id ? 1 : 0;
}

function rankExpenses(entries) {
    const pool = entries.filter((e) => e.kind === "OUT");
    pool.sort(byValueThenId);
    return pool;
}

function greedyCut(entries, target) {
    const pool = rankExpenses(entries);
    const chosen = [];
    let acc = 0;
    let idx = 0;
    while (idx < pool.length) {
        const cand = pool[idx];
        idx += 1;
        if (cand.cents <= 0) {
            continue;
        }
        chosen.push(cand);
        acc = acc + cand.cents;
        if (acc >= target) {
            break;
        }
    }
    if (acc < target) {
        let maxCut = 0;
        for (const e of pool) {
            maxCut += e.cents;
        }
        return { chosen: null, acc: maxCut };
    }
    return { chosen, acc };
}

function aggregate(expenses, keyFn, kindOnly) {
    const totals = {};
    for (const e of expenses) {
        if (kindOnly !== undefined && e.kind !== kindOnly) {
            continue;
        }
        const k = keyFn(e);
        if (totals[k] === undefined) {
            totals[k] = 0;
        }
        totals[k] += e.cents;
    }
    return totals;
}

function topCategories(totals, n) {
    const items = Object.keys(totals).map((k) => ({ cat: k, spent: totals[k] }));
    items.sort((a, b) => {
        if (a.spent !== b.spent) {
            return b.spent - a.spent;
        }
        return a.cat < b.cat ? -1 : a.cat > b.cat ? 1 : 0;
    });
    return items.slice(0, n);
}

function balanceStats(entries) {
    if (entries.length === 0) {
        return { min: 0, max: 0, avg: 0 };
    }
    let mn = entries[0].cents;
    let mx = entries[0].cents;
    let total = 0;
    let i = 1;
    while (i < entries.length) {
        const c = entries[i].cents;
        if (c < mn) {
            mn = c;
        }
        if (c > mx) {
            mx = c;
        }
        total += c;
        i++;
    }
    total += entries[0].cents;
    const avg = total / entries.length;
    return { min: mn, max: mx, avg };
}

function binaryLookup(sortedIds, target) {
    let lo = 0;
    let hi = sortedIds.length - 1;
    while (lo <= hi) {
        const mid = Math.floor((lo + hi) / 2);
        if (sortedIds[mid] === target) {
            return mid;
        } else if (sortedIds[mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

function fmt2(value) {
    const v = Math.abs(value) < 1e-9 ? 0 : value;
    if (Number.isInteger(v)) {
        return v.toFixed(2);
    }
    return Math.round(v * 100) / 100 >= 0 ? v.toFixed(2) : v.toFixed(2);
}

module.exports = { rankExpenses, greedyCut, aggregate, topCategories, balanceStats, binaryLookup, fmt2 };

function pct(part, whole) {
    if (whole === 0) {
        return fmt2(0.0);
    }
    const scale = whole > 0 ? whole : -whole;
    const mag = part > 0 ? part : -part;
    const num = mag * 100 * 100;
    const q = Math.floor((num * 2 + scale) / (2 * scale));
    return fmt2(q / 100);
}

module.exports.pct = pct;
