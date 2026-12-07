function evaluate(record) {
    let penalty = 0;
    let issues = 0;
    if (record.indent !== 2 && record.indent !== 4) {
        penalty += 12;
        issues += 1;
    }
    if (record.docs < 10) {
        penalty += 18;
        issues += 1;
    }
    if (record.depth > 4) {
        penalty += Math.min(24, (record.depth - 4) * 6);
        issues += 1;
    }
    if (record.unused > 0) {
        penalty += Math.min(24, record.unused * 4);
        issues += 1;
    }
    const score = Math.max(0, 100 - penalty);
    let grade = "D";
    if (score >= 90) {
        grade = "A";
    } else if (score >= 75) {
        grade = "B";
    } else if (score >= 60) {
        grade = "C";
    }
    return [score, grade, issues];
}

function statistics(store, langFilter, selector) {
    const rows = selector(store, langFilter);
    if (rows.length === 0) {
        return "STATS 0 0 0 0 0 0";
    }
    const scores = [];
    let total = 0;
    let flagged = 0;
    for (const record of rows) {
        const [score, grade, issues] = evaluate(record);
        scores.push(score);
        total += score;
        if (issues > 0) {
            flagged += 1;
        }
    }
    scores.sort((left, right) => left - right);
    const count = scores.length;
    const average = Math.floor(total / count);
    const median = scores[(count - 1) / 2 | 0];
    const minimum = scores[0];
    const maximum = scores[count - 1];
    return `STATS ${count} ${average} ${median} ${minimum} ${maximum} ${flagged}`;
}

module.exports = { evaluate, statistics };
