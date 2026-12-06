#include "app.hpp"

std::vector<std::string> topDocuments(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2u) {
        return {"ERR SYNTAX"};
    }
    int k = 0;
    if (!validK(args[0], k)) {
        return {"ERR ARG"};
    }
    bool isAll = false;
    DocType dtype = DocType::Invoice;
    if (!parseTypeOrAll(args[1], isAll, dtype)) {
        return {"ERR ARG"};
    }
    std::vector<Document> selected;
    for (const Document &doc : store.docs) {
        if (isAll || doc.dtype == dtype) {
            selected.push_back(doc);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Document &left, const Document &right) {
        if (left.amount != right.amount) {
            return left.amount > right.amount;
        }
        if (left.due != right.due) {
            return left.due < right.due;
        }
        return left.id < right.id;
    });
    int available = static_cast<int>(selected.size());
    int limit = k < available ? k : available;
    std::vector<std::string> result;
    result.push_back("OK TOP " + std::to_string(limit));
    for (int index = 0; index < limit; index += 1) {
        result.push_back(selected[index].line());
    }
    return result;
}
