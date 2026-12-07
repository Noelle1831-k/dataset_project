#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

int compare_text(const string &left, const string &right) {
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

bool request_before(const Request *left, const Request *right, const string &mode) {
    if (mode == "req") return compare_text(left->req, right->req) < 0;
    if (mode == "days") {
        if (left->days != right->days) return left->days > right->days;
        return compare_text(left->req, right->req) < 0;
    }
    if (mode == "emp") {
        const int by_emp = compare_text(left->emp, right->emp);
        if (by_emp != 0) return by_emp < 0;
        return compare_text(left->req, right->req) < 0;
    }
    if (left->start_ord != right->start_ord) return left->start_ord < right->start_ord;
    return compare_text(left->req, right->req) < 0;
}

}  // namespace

vector<string> engine::filter_requests(const Registry &registry, const Args &args) {
    require_keys(args, {}, {"req", "emp", "status", "dept", "sort"});
    const auto req_it = args.find("req");
    const auto emp_it = args.find("emp");
    const auto dept_it = args.find("dept");
    const auto status_it = args.find("status");
    const auto sort_it = args.find("sort");
    const string wanted_status = status_it == args.end() ? "" : parse_status(status_it->second);
    const string mode = sort_it == args.end() ? "start" : sort_it->second;
    if (mode != "start" && mode != "req" && mode != "days" && mode != "emp") {
        throw CommandError(Status::BadArg);
    }
    vector<const Request *> selected;
    for (const auto &entry : registry.requests) {
        const Request &item = entry.second;
        if (req_it != args.end() && item.req != req_it->second) continue;
        if (emp_it != args.end() && item.emp != emp_it->second) continue;
        if (!wanted_status.empty() && item.status != wanted_status) continue;
        if (dept_it != args.end()) {
            const auto person = registry.employees.find(item.emp);
            if (person == registry.employees.end() || person->second.dept != dept_it->second) {
                continue;
            }
        }
        selected.push_back(&item);
    }
    sort(selected.begin(), selected.end(), [&mode](const Request *left, const Request *right) {
        return request_before(left, right, mode);
    });
    vector<string> lines{"OK FILTER count=" + to_string(selected.size())};
    for (const Request *item : selected) {
        lines.push_back("ROW req=" + item->req + " emp=" + item->emp +
                        " start=" + to_string(item->start) +
                        " days=" + to_string(item->days) +
                        " status=" + item->status + " reason=" + item->reason);
    }
    return lines;
}
