#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

Employee engine::build_employee(const string &emp, const string &name,
                                 const string &dept, i64 balance) {
    return Employee{parse_text(emp, 16), parse_text(name, 20),
                    parse_text(dept, 8), balance, 0};
}

Request engine::build_request(const string &req, const string &emp,
                              const string &start, i64 days,
                              const string &reason) {
    const string request_id = parse_text(req, 16);
    const string employee_id = parse_text(emp, 16);
    const i64 start_ord = parse_date(start);
    return Request{request_id, employee_id, stoll(start), start_ord, days,
                   parse_text(reason, 20), PENDING, "-", "-"};
}

i64 engine::request_end(const Request &request) {
    return request.start_ord + request.days - 1;
}

i64 engine::employee_capacity(const Employee &employee) {
    return employee.balance + employee.used;
}

string engine::parse_status(const string &value) {
    string status = value;
    transform(status.begin(), status.end(), status.begin(),
              [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    if (status == PENDING || status == APPROVED ||
        status == REJECTED || status == CANCELLED) {
        return status;
    }
    throw CommandError(Status::BadArg);
}

string engine::parse_decision(const string &value) {
    string choice = value;
    transform(choice.begin(), choice.end(), choice.begin(),
              [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    if (choice == "approve") return APPROVED;
    if (choice == "reject") return REJECTED;
    throw CommandError(Status::BadArg);
}
