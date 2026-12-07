"""Column selection, format rendering and conversion fingerprints."""
from parser import valid_format, valid_name
from store import find_col, find_ds

FNV_OFFSET = 2166136261
FNV_PRIME = 16777619
MASK32 = 4294967295


def fnv1a(text):
    digest = FNV_OFFSET
    for ch in text:
        digest ^= ord(ch)
        digest = (digest * FNV_PRIME) & MASK32
    return digest


def cell_text(col, raw, fmt):
    """Render one cell token according to output format and column type."""
    if raw == "NULL":
        return "null" if fmt == "json" else ""
    if col["type"] == "bool":
        if fmt in ("json", "xml"):
            return "true" if raw == "1" else "false"
        return raw
    if fmt == "json" and col["type"] == "str":
        return '"' + raw + '"'
    return raw


def select_cols(ds, spec):
    """Resolve `*` or a comma list into unique ascending column indices."""
    if spec == "*":
        return list(range(len(ds["cols"])))
    indices = []
    for part in spec.split(","):
        idx = find_col(ds, part)
        if idx < 0 or idx in indices:
            return None
        indices.append(idx)
    return indices


def render(ds, fmt, indices):
    cols = ds["cols"]
    if fmt == "csv" or fmt == "tsv":
        sep = "," if fmt == "csv" else "\t"
        rowsep = ";" if fmt == "csv" else "\n"
        parts = [sep.join(cols[i]["name"] for i in indices)]
        for row in ds["rows"]:
            parts.append(sep.join(cell_text(cols[i], row["cells"][i], fmt) for i in indices))
        return rowsep.join(parts)
    if fmt == "json":
        head = ",".join('"' + cols[i]["name"] + '"' for i in indices)
        body = []
        for row in ds["rows"]:
            body.append("[" + ",".join(cell_text(cols[i], row["cells"][i], fmt) for i in indices) + "]")
        return '{"columns":[' + head + '],"rows":[' + ",".join(body) + "]}"
    head = ",".join(cols[i]["name"] for i in indices)
    body = []
    for row in ds["rows"]:
        inner = "".join(
            "<{0}>{1}</{0}>".format(cols[i]["name"], cell_text(cols[i], row["cells"][i], fmt))
            for i in indices
        )
        body.append("<row>" + inner + "</row>")
    return '<data cols="' + head + '">' + "".join(body) + "</data>"


def cmd_conv(store, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    name, fmt, spec = args[0], args[1], args[2]
    if not valid_name(name):
        return "ERR BAD_NAME"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    if not valid_format(fmt):
        return "ERR BAD_FORMAT"
    indices = select_cols(ds, spec)
    if indices is None:
        return "ERR BAD_ARG"
    payload = render(ds, fmt, indices)
    return "OK CONV {} {} {} {} {} {}".format(
        name, fmt, len(indices), len(ds["rows"]), len(payload), fnv1a(payload)
    )
