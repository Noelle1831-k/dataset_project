#include "app.hpp"

uint32_t fnv1a(const std::string &text) {
    uint32_t digest = 2166136261u;
    for (std::size_t idx = 0; idx < text.size(); idx += 1) {
        digest ^= static_cast<unsigned char>(text[idx]);
        digest *= 16777619u;
    }
    return digest;
}

std::string cellText(const std::string &raw, const std::string &ctype, const std::string &fmt) {
    if (raw == "NULL") {
        return fmt == "json" ? "null" : "";
    }
    if (ctype == "bool") {
        if (fmt == "json" || fmt == "xml") {
            return raw == "1" ? "true" : "false";
        }
        return raw;
    }
    if (fmt == "json" && ctype == "str") {
        return "\"" + raw + "\"";
    }
    return raw;
}

bool selectCols(const Dataset &ds, const std::string &spec, std::vector<int> *out) {
    out->clear();
    if (spec == "*") {
        for (std::size_t idx = 0; idx < ds.cols.size(); idx += 1) {
            out->push_back(static_cast<int>(idx));
        }
        return true;
    }
    std::size_t start = 0;
    while (start <= spec.size()) {
        std::size_t comma = spec.find(',', start);
        std::string part = comma == std::string::npos ? spec.substr(start) : spec.substr(start, comma - start);
        int idx = findCol(ds, part);
        if (idx < 0) {
            return false;
        }
        for (std::size_t seen = 0; seen < out->size(); seen += 1) {
            if ((*out)[seen] == idx) {
                return false;
            }
        }
        out->push_back(idx);
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    return true;
}

std::string renderPayload(const Dataset &ds, const std::string &fmt, const std::vector<int> &indices) {
    if (fmt == "csv" || fmt == "tsv") {
        std::string sep = fmt == "csv" ? "," : "\t";
        std::string rowsep = fmt == "csv" ? ";" : "\n";
        std::string payload;
        for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
            if (pos > 0) {
                payload += sep;
            }
            payload += ds.cols[indices[pos]].name;
        }
        for (std::size_t ridx = 0; ridx < ds.rows.size(); ridx += 1) {
            payload += rowsep;
            for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
                if (pos > 0) {
                    payload += sep;
                }
                int cidx = indices[pos];
                payload += cellText(getCell(ds, static_cast<int>(ridx), cidx), ds.cols[cidx].type, fmt);
            }
        }
        return payload;
    }
    if (fmt == "json") {
        std::string payload = "{\"columns\":[";
        for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
            if (pos > 0) {
                payload += ",";
            }
            payload += "\"" + ds.cols[indices[pos]].name + "\"";
        }
        payload += "],\"rows\":[";
        for (std::size_t ridx = 0; ridx < ds.rows.size(); ridx += 1) {
            if (ridx > 0) {
                payload += ",";
            }
            payload += "[";
            for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
                if (pos > 0) {
                    payload += ",";
                }
                int cidx = indices[pos];
                payload += cellText(getCell(ds, static_cast<int>(ridx), cidx), ds.cols[cidx].type, fmt);
            }
            payload += "]";
        }
        payload += "]}";
        return payload;
    }
    std::string payload = "<data cols=\"";
    for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
        if (pos > 0) {
            payload += ",";
        }
        payload += ds.cols[indices[pos]].name;
    }
    payload += "\">";
    for (std::size_t ridx = 0; ridx < ds.rows.size(); ridx += 1) {
        payload += "<row>";
        for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
            int cidx = indices[pos];
            std::string name = ds.cols[cidx].name;
            payload += "<" + name + ">";
            payload += cellText(getCell(ds, static_cast<int>(ridx), cidx), ds.cols[cidx].type, fmt);
            payload += "</" + name + ">";
        }
        payload += "</row>";
    }
    payload += "</data>";
    return payload;
}

std::string cmdConv(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    const std::string &fmt = args[1];
    const std::string &spec = args[2];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    if (!validFormat(fmt)) {
        return "ERR BAD_FORMAT";
    }
    std::vector<int> indices;
    if (!selectCols(*ds, spec, &indices)) {
        return "ERR BAD_ARG";
    }
    std::string payload = renderPayload(*ds, fmt, indices);
    return "OK CONV " + name + " " + fmt + " " + std::to_string(indices.size()) + " " +
        std::to_string(ds->rows.size()) + " " + std::to_string(payload.size()) + " " +
        std::to_string(fnv1a(payload));
}
