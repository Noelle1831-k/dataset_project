#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

Status buildRecord(i64 id, const string &path, i64 size,
                   const string &category, Record &record) {
    if (id < 1 || id > 999999) return Status::BadArg;
    if (size < 0 || size > 2147483647) return Status::BadArg;
    if (path.empty() || path.size() > 64) return Status::BadArg;
    for (char ch : path) {
        if (isspace(static_cast<unsigned char>(ch))) return Status::BadArg;
    }
    if (category.empty() || category.size() > 32) return Status::BadArg;
    if (category[0] < 'a' || category[0] > 'z') return Status::BadArg;
    for (char ch : category) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
                  ch == '_';
        if (!ok) return Status::BadArg;
    }
    record.id = id;
    record.path = path;
    record.size = size;
    record.category = category;
    return Status::Ok;
}

string describe(const Record &record) {
    return "id=" + to_string(record.id) + " path=" + record.path +
           " size=" + to_string(record.size) + " category=" + record.category;
}

bool compareRecords(const Record &left, const Record &right) {
    if (left.size != right.size) return left.size > right.size;
    return left.id < right.id;
}

const char *statusText(Status status) {
    if (status == Status::BadArg) return "ARG";
    if (status == Status::NotFound) return "NOT_FOUND";
    if (status == Status::Empty) return "EMPTY";
    if (status == Status::Exists) return "EXISTS";
    if (status == Status::Syntax) return "SYNTAX";
    return "OK";
}
}  // namespace engine
