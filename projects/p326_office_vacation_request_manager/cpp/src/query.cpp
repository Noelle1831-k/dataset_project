#include "app.hpp"

namespace app {

static std::string format_req(const Request& row) {
    return "REQ " + std::to_string(row.id) + " " + row.emp + " " +
           std::to_string(row.days) + " " + std::to_string(row.start) + " " +
           kind_name(row.kind) + " " + status_name(row.status) + " " +
           std::to_string(row.priority);
}

static bool matches_filter(const Request& row, int wanted_status, int wanted_kind) {
    if (wanted_status >= 0 && row.status != wanted_status) {
        return false;
    }
    if (wanted_kind >= 0 && row.kind != wanted_kind) {
        return false;
    }
    return true;
}

static void collect_rows(Store& st, int wanted_status, int wanted_kind, std::vector<Request>& rows) {
    for (std::size_t i = 0; i < st.requests.size(); i += 1) {
        if (matches_filter(st.requests[i], wanted_status, wanted_kind)) {
            rows.push_back(st.requests[i]);
        }
    }
}

static bool ledger_parts(Store& st, const std::string& emp,
                         int& limit, int& used, int& avail) {
    Employee* ledger = st.find_emp(emp);
    if (ledger == NULL) {
        return false;
    }
    limit = ledger->limit;
    used = ledger->used;
    if (used < 0) {
        used = 0;
    }
    avail = limit - used;
    if (avail < 0) {
        avail = 0;
    }
    return true;
}

void cmd_get(Store& st, const Tokens& tk, Lines& out) {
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
    out.push_back(format_req(*row));
}

void cmd_list(Store& st, const Tokens& tk, Lines& out) {
    if (tk.size() > 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int wanted_status = -1;
    int wanted_kind = -1;
    if (tk.size() >= 2) {
        bool ok = true;
        wanted_status = parse_filter(tk[1], false, ok);
        if (!ok) {
            out.push_back("ERR ARG");
            return;
        }
    }
    if (tk.size() == 3) {
        bool ok = true;
        wanted_kind = parse_filter(tk[2], true, ok);
        if (!ok) {
            out.push_back("ERR ARG");
            return;
        }
    }
    std::vector<Request> rows;
    collect_rows(st, wanted_status, wanted_kind, rows);
    out.push_back("LIST " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(format_req(rows[i]));
    }
}

void cmd_status(Store& st, const Tokens& tk, Lines& out) {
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
    int limit = 0;
    int used = 0;
    int avail = 0;
    bool known = ledger_parts(st, row->emp, limit, used, avail);
    (void)limit;
    if (!known) {
        used = 0;
        avail = 0;
    }
    out.push_back("STATUS " + std::to_string(rid) + " " + status_name(row->status) +
                  " " + row->emp + " " + std::to_string(used) + " " + std::to_string(avail));
}

void cmd_balance(Store& st, const Tokens& tk, Lines& out) {
    if (tk.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (!valid_emp(tk[1])) {
        out.push_back("ERR ARG");
        return;
    }
    int limit = 0;
    int used = 0;
    int avail = 0;
    if (!ledger_parts(st, tk[1], limit, used, avail)) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    out.push_back("BALANCE " + tk[1] + " " + std::to_string(limit) + " " +
                  std::to_string(used) + " " + std::to_string(avail));
}

}  // namespace app
