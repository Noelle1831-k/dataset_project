#include "app.hpp"

namespace app {

Entry::Entry() {
    action = "";
    old_limit = 0;
    has_row = false;
}

History::History() {
    seq = 0;
}

void History::push(const Entry& entry) {
    if (static_cast<int>(entries.size()) >= 200) {
        entries.erase(entries.begin());
    }
    entries.push_back(entry);
    seq += 1;
}

int History::size() const {
    return static_cast<int>(entries.size());
}

bool History::pop(Entry& out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

static void restore_fields(Request& row, const Request& snap) {
    row.days = snap.days;
    row.start = snap.start;
    row.kind = snap.kind;
    row.priority = snap.priority;
    row.status = snap.status;
}

static void refund(Store& st, const std::string& emp, int days) {
    Employee* ledger = st.find_emp(emp);
    if (ledger == NULL) {
        return;
    }
    ledger->used -= days;
    if (ledger->used < 0) {
        ledger->used = 0;
    }
}

void apply_undo(Store& st, History& hist, const Tokens& tk, Lines& out) {
    (void)tk;
    Entry entry;
    if (!hist.pop(entry)) {
        out.push_back("ERR EMPTY");
        return;
    }
    std::string action = entry.action;
    int rid = entry.has_row ? entry.row.id : 0;
    if (action == "ADD") {
        st.remove_req(rid);
    } else if (action == "UPDATE") {
        Request* row = st.find_req(rid);
        if (row != NULL) {
            restore_fields(*row, entry.row);
        }
    } else if (action == "DEL") {
        st.insert_req(entry.row);
        if (entry.row.status == ST_APPROVED) {
            Employee* ledger = st.ensure_emp(entry.row.emp);
            if (ledger != NULL) {
                ledger->used += entry.row.days;
            }
        }
    } else if (action == "APPROVE") {
        Request* row = st.find_req(rid);
        if (row != NULL) {
            row->status = ST_PENDING;
            refund(st, row->emp, row->days);
        }
    } else if (action == "REJECT") {
        Request* row = st.find_req(rid);
        if (row != NULL) {
            row->status = ST_PENDING;
        }
    } else if (action == "LIMIT") {
        Employee* ledger = st.find_emp(entry.emp);
        if (ledger != NULL) {
            ledger->limit = entry.old_limit;
        }
        rid = 0;
    }
    out.push_back("OK UNDO " + action + " " + std::to_string(rid));
}

void cmd_history(Store& st, History& hist, const Tokens& tk, Lines& out) {
    (void)st;
    if (tk.size() != 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    out.push_back("HISTORY " + std::to_string(hist.size()));
    for (std::size_t i = 0; i < hist.entries.size(); i += 1) {
        const Entry& entry = hist.entries[i];
        int rid = entry.has_row ? entry.row.id : 0;
        out.push_back("H " + std::to_string(static_cast<int>(i) + 1) + " " +
                      entry.action + " " + std::to_string(rid));
    }
}

}  // namespace app
