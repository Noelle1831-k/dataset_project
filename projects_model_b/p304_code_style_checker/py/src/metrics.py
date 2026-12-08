"""Statistical rollups and canonical report formatting."""

import domain
import lexer


class MetricsCalculator:
    """Compute exact integer summaries over the audited score population."""

    def summarize(self, records):
        """Return counts and order statistics without floating-point values."""
        scores = sorted(record.score for record in records if record.audits > 0)
        total = len(records)
        audited = len(scores)
        counts = {status: 0 for status in domain.STATUSES}
        for record in records:
            counts[record.status] += 1
        if audited == 0:
            average = median = minimum = maximum = 0
        else:
            average = sum(scores) // audited
            middle = audited // 2
            if audited % 2 == 1:
                median = scores[middle]
            else:
                median = (scores[middle - 1] + scores[middle]) // 2
            minimum, maximum = scores[0], scores[-1]
        return {
            "files": total,
            "audited": audited,
            "clean": counts["CLEAN"],
            "review": counts["REVIEW"],
            "block": counts["BLOCK"],
            "pending": counts["PENDING"],
            "avg": average,
            "median": median,
            "min": minimum,
            "max": maximum,
        }


def handle_report(registry, tokens, calculator):
    """Print an aggregate report or detail for one registered file."""
    if len(tokens) > 2:
        return ["ERR ARG_COUNT"]
    if len(tokens) == 1:
        stats = calculator.summarize(registry.records())
        return [
            "OK REPORT " + " ".join(f"{key}={value}" for key, value in stats.items())
        ]
    file_id, error = lexer.decode_id(tokens[1])
    if error:
        return ["ERR " + error]
    record = registry.get(file_id)
    if record is None:
        return ["ERR NOT_FOUND"]
    return [
        f"FILE id={record.file_id} path={record.path} lang={record.lang} lines={record.lines} "
        f"score={record.score} grade={record.grade} status={record.status} audits={record.audits}",
        f"VARS indent={record.indent} naming={record.naming} unused={record.unused} docs={record.docs}",
    ]
