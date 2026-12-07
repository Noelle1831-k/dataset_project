"""Integer aggregate statistics and report formatting."""

from store import code_lines


def stats(entries):
    files = len(entries)
    total_loc = 0
    total_code = 0
    total_blank = 0
    total_comment = 0
    total_cplx = 0
    codes = []
    for entry in entries:
        code = code_lines(entry)
        total_loc += entry["loc"]
        total_code += code
        total_blank += entry["blank"]
        total_comment += entry["comment"]
        total_cplx += entry["cplx"]
        codes.append(code)
    codes.sort()
    if files == 0:
        return {
            "files": 0, "loc": 0, "code": 0, "blank": 0, "comment": 0,
            "cplx": 0, "mean": 0, "median": 0, "max": 0, "outliers": 0,
        }
    mean = total_code // files
    median = codes[(files - 1) // 2]
    maximum = codes[files - 1]
    outliers = 0
    for code in codes:
        if code > mean:
            outliers += 1
    return {
        "files": files,
        "loc": total_loc,
        "code": total_code,
        "blank": total_blank,
        "comment": total_comment,
        "cplx": total_cplx,
        "mean": mean,
        "median": median,
        "max": maximum,
        "outliers": outliers,
    }


def format_stats(summary):
    fields = (
        "files", "loc", "code", "blank", "comment",
        "cplx", "mean", "median", "max", "outliers",
    )
    parts = []
    for name in fields:
        parts.append(name + "=" + str(summary[name]))
    return "OK STATS " + " ".join(parts)
