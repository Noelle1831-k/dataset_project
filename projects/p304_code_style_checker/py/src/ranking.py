import analytics
import query


def ranked(store, lang_filter, min_score):
    rows = []
    for record in query.select(store, lang_filter):
        score, grade, issues = analytics.evaluate(record)
        if score < min_score:
            continue
        rows.append((record.file_id, score, grade, issues))
    return sort_rows(rows)


def sort_rows(rows):
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows


def rank_lines(store, lang_filter, limit, min_score):
    rows = ranked(store, lang_filter, min_score)
    returned = rows[:limit]
    lines = ["RANK " + str(len(returned))]
    for file_id, score, grade, issues in returned:
        lines.append(f"ITEM {file_id} {score} {grade}")
    return lines
