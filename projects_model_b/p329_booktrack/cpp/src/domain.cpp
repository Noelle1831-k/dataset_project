#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

constexpr i64 kMaxPages = 1000000;

}  // namespace

Status engine::dom_profile(const string &user, const string &name, i64 goal,
                           Profile &profile) {
    if (user.size() > 31 || name.size() > 63 || goal < 1 || goal > kMaxPages) {
        return Status::Range;
    }
    profile.user = user;
    profile.name = name;
    profile.goal = goal;
    return Status::Ok;
}

Status engine::dom_entry(const string &user, const string &book,
                         const string &title, i64 total, i64 pages, int status,
                         Entry &entry) {
    if (user.size() > 31 || book.size() > 31 || title.size() > 63) {
        return Status::Range;
    }
    if (total < 1 || total > kMaxPages || pages < 0 || pages > total) {
        return Status::Range;
    }
    if (status < 0 || status > 2) {
        return Status::Range;
    }
    if ((status == 2 && pages != total) || (status == 0 && pages != 0)) {
        return Status::Range;
    }
    entry.user = user;
    entry.book = book;
    entry.title = title;
    entry.total = total;
    entry.pages = pages;
    entry.status = status;
    return Status::Ok;
}

Status engine::dom_parse_status(const string &text, int &status) {
    if (text == "want") {
        status = 0;
        return Status::Ok;
    }
    if (text == "reading") {
        status = 1;
        return Status::Ok;
    }
    if (text == "read") {
        status = 2;
        return Status::Ok;
    }
    return Status::State;
}

string engine::dom_status_name(int status) {
    if (status == 1) {
        return "reading";
    }
    if (status == 2) {
        return "read";
    }
    return "want";
}

i64 engine::dom_entry_pct(const Entry &entry) {
    return (entry.pages * 100) / entry.total;
}
