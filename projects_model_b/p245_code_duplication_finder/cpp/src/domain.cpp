#include "common.hpp"

using namespace std;

namespace engine {

SourceFile make_source_file(const string &name, const vector<int> &token_ids) {
    if (token_ids.empty() || static_cast<int>(token_ids.size()) > MAX_TOKENS) {
        throw Fault{Status::Range};
    }
    SourceFile file;
    file.name = name;
    file.token_ids = token_ids;
    return file;
}

string render_block(const Block &block) {
    ostringstream out;
    out << "BLOCK len=" << block.length
        << " a=" << block.a_name << ':' << block.a_line
        << " b=" << block.b_name << ':' << block.b_line
        << " first=" << block.first_token;
    return out.str();
}

bool block_less(const Block &left, const Block &right) {
    if (left.length != right.length) return left.length > right.length;
    if (left.a_name != right.a_name) return left.a_name < right.a_name;
    if (left.a_line != right.a_line) return left.a_line < right.a_line;
    if (left.b_name != right.b_name) return left.b_name < right.b_name;
    return left.b_line < right.b_line;
}

}  // namespace engine
