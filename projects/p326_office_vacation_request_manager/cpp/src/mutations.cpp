#include "app.hpp"

namespace app {

static bool read_fields(const Tokens& tk, std::size_t pos,
                        int& days, int& start, int& kind, int& prio) {
    int parsed_kind = -1;
    if (!parse_int(tk[pos], 1, 60, days)) {
        return false;
    }
    if (!parse_int(tk[pos + 1], 1, 365, start)) {
        return false;
    }
    if (!tk[pos + 2].empty()) {
        parsed_kind = parse_kind(tk[pos + 2]);
    }
    if (parsed_kind < 0) {
        return false;
    }
    if (!parse_int(tk[pos + 3], 1, 9, prio)) {
        return false;
    }
    if (start + days - 1 > 365) {
        return false;
    }
    kind = parsed_kind;
    return true;
}

static bool overlaps(const Store& st, const std::string& emp, int start, int days, int skip_id) {
    int last = start + days - 1;
    for (std::size_t i = 0; i < st.requests.size(); i += 1) {
        const Request& row = st.requests[i];
        if (row.emp != emp || row.status != ST_APPROVED) {
            continue;
        }
        if (row.id == skip_id) {
            continue;
        }
        if (start <= row.end_day() && row.start <= last) {
            return true;
        }
    }
    return false;
}

void cmd_add(Store& st, History& hist, const Tokens& tk, Lines& out) {
    if (tk.size() != 6) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (!valid_emp(tk[1])) {
        out.push_back("ERR ARG");
        return;
    }
    int days = 0;
    int start = 0;
    int kind = -1;
    int prio = 0;
    if (!read_fields(tk, 2, days, start, kind, prio)) {
        out.push_back("ERR ARG");
        return;
    }
    Employee* ledger = st.ensure_emp(tk[1]);
    if (ledger == NULL || st.next_id > 999999) {
        out.push_back("ERR LIMIT");
        return;
    }
    Request row(st.next_id, tk[1], days, start, kind, prio);
    if (!st.insert_req(row)) {
        out.push_back("ERR LIMIT");
        return;
    }
    st.next_id += 1;
    Entry entry;
    entry.action = "ADD";
    entry.row = row.snapshot();
    entry.has_row = true;
    hist.push(entry);
    out.push_back("OK ADD " + std::to_string(row.id) + " PENDING");
}

void cmd_update(Store& st, History& hist, const Tokens& tk, Lines& out) {
    if (tk.size() != 6) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int rid = 0;
    if (!parse_int(tk[1], 1, 999999, rid)) {
        out.push_back("ERR ARG");
        return;
    }
    int days = 0;
    int start = 0;
    int kind = -1;
    int prio = 0;
    if (!read_fields(tk, 2, days, start, kind, prio)) {
        out.push_back("ERR ARG");
        return;
    }
    Request* row = st.find_req(rid);
    if (row == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    if (row->status != ST_PENDING) {
        out.push_back("ERR STATE");
        return;
    }
    Entry entry;
    entry.action = "UPDATE";
    entry.row = row->snapshot();
    entry.has_row = true;
    hist.push(entry);
    row->days = days;
    row->start = start;
    row->kind = kind;
    row->priority = prio;
    out.push_back("OK UPDATE " + std::to_string(rid));
}

void cmd_del(Store& st, History& hist, const Tokens& tk, Lines& out) {
    if (tk.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int rid = 0;
    if (!parse_int(tk[1], 1, 999999, rid)) {
        out.push_back("ERR ARG");
        return;
    }
    Request* row = st.find_req(rid);
    if (row == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    Entry entry;
    entry.action = "DEL";
    entry.row = row->snapshot();
    entry.has_row = true;
    hist.push(entry);
    if (row->status == ST_APPROVED) {
        Employee* ledger = st.find_emp(row->emp);
        if (ledger != NULL) {
            ledger->used -= row->days;
            if (ledger->used < 0) {
                ledger->used = 0;
            }
        }
    }
    st.remove_req(rid);
    out.push_back("OK DEL " + std::to_string(rid));
}

void cmd_approve(Store& st, History& hist, const Tokens& tk, Lines& out) {
    if (tk.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int rid = 0;
    if (!parse_int(tk[1], 1, 999999, rid)) {
        out.push_back("ERR ARG");
        return;
    }
    Request* row = st.find_req(rid);
    if (row == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    if (row->status != ST_PENDING) {
        out.push_back("ERR STATE");
        return;
    }
    Employee* ledger = st.ensure_emp(row->emp);
    if (ledger == NULL) {
        out.push_back("ERR LIMIT");
        return;
    }
    if (ledger->used + row->days > ledger->limit) {
        out.push_back("ERR BALANCE");
        return;
    }
    if (overlaps(st, row->emp, row->start, row->days, row->id)) {
        out.push_back("ERR OVERLAP");
        return;
    }
    Entry entry;
    entry.action = "APPROVE";
    entry.row = row->snapshot();
    entry.has_row = true;
    hist.push(entry);
    row->status = ST_APPROVED;
    ledger->used += row->days;
    out.push_back("OK APPROVE " + std::to_string(rid) + " " + std::to_string(ledger->used));
}

void cmd_reject(Store& st, History& hist, const Tokens& tk, Lines& out) {
    if (tk.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int rid = 0;
    if (!parse_int(tk[1], 1, 999999, rid)) {
        out.push_back("ERR ARG");
        return;
    }
    Request* row = st.find_req(rid);
    if (row == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    if (row->status != ST_PENDING) {
        out.push_back("ERR STATE");
        return;
    }
    Entry entry;
    entry.action = "REJECT";
    entry.row = row->snapshot();
    entry.has_row = true;
    hist.push(entry);
    row->status = ST_REJECTED;
    out.push_back("OK REJECT " + std::to_string(rid));
}

void cmd_setlimit(Store& st, History& hist, const Tokens& tk, Lines& out) {
    if (tk.size() != 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!valid_emp(tk[1]) || !parse_int(tk[2], 1, 60, limit)) {
        out.push_back("ERR ARG");
        return;
    }
    Employee* ledger = st.ensure_emp(tk[1]);
    if (ledger == NULL) {
        out.push_back("ERR LIMIT");
        return;
    }
    Entry entry;
    entry.action = "LIMIT";
    entry.emp = tk[1];
    entry.old_limit = ledger->limit;
    entry.has_row = false;
    hist.push(entry);
    ledger->limit = limit;
    out.push_back("OK LIMIT " + tk[1] + " " + std::to_string(limit));
}

}  // namespace app
