#include "app.hpp"

std::vector<std::string> listDocuments(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2u) {
        return {"ERR SYNTAX"};
    }
    bool isAll = false;
    DocType dtype = DocType::Invoice;
    if (!parseTypeOrAll(args[0], isAll, dtype)) {
        return {"ERR ARG"};
    }
    const std::string &status = args[1];
    if (status != "ALL" && status != "ACTIVE" && status != "EXPIRED") {
        return {"ERR ARG"};
    }
    std::vector<Document> rows;
    for (const Document &doc : store.docs) {
        if (!isAll && doc.dtype != dtype) {
            continue;
        }
        if (status != "ALL" && doc.status() != status) {
            continue;
        }
        rows.push_back(doc);
    }
    std::sort(rows.begin(), rows.end(), [](const Document &left, const Document &right) {
        return left.id < right.id;
    });
    std::vector<std::string> result;
    result.push_back("OK LIST " + std::to_string(rows.size()));
    for (const Document &doc : rows) {
        result.push_back(doc.line());
    }
    return result;
}
