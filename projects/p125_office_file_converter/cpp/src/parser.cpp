#include "app.hpp"

#include <sstream>

namespace app {

static long long base_cost(const std::string &src, const std::string &dst) {
    if (src == "DOCX" && dst == "PDF") {
        return 40;
    }
    if (src == "DOCX" && dst == "TXT") {
        return 22;
    }
    if (src == "DOCX" && dst == "PNG") {
        return 70;
    }
    if (src == "XLSX" && dst == "CSV") {
        return 18;
    }
    if (src == "XLSX" && dst == "PDF") {
        return 44;
    }
    if (src == "CSV" && dst == "XLSX") {
        return 26;
    }
    if (src == "CSV" && dst == "PDF") {
        return 34;
    }
    if (src == "PPTX" && dst == "PDF") {
        return 52;
    }
    if (src == "PPTX" && dst == "PNG") {
        return 78;
    }
    if (src == "PNG" && dst == "JPG") {
        return 30;
    }
    if (src == "PNG" && dst == "PDF") {
        return 48;
    }
    if (src == "JPG" && dst == "PNG") {
        return 32;
    }
    if (src == "JPG" && dst == "PDF") {
        return 50;
    }
    if (src == "PDF" && dst == "DOCX") {
        return 60;
    }
    if (src == "PDF" && dst == "TXT") {
        return 28;
    }
    if (src == "PDF" && dst == "PNG") {
        return 66;
    }
    if (src == "PDF" && dst == "JPG") {
        return 62;
    }
    return -1;
}

static long long loss_penalty(const std::string &dst) {
    if (dst == "JPG") {
        return 12;
    }
    if (dst == "PNG") {
        return 6;
    }
    if (dst == "TXT") {
        return 5;
    }
    if (dst == "CSV") {
        return 3;
    }
    return 2;
}

std::string to_upper(const std::string &text) {
    std::string out = text;
    for (std::size_t index = 0; index < out.size(); ++index) {
        char ch = out[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}

std::vector<std::string> tokenize_line(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

void expect_args(const std::vector<std::string> &args, std::size_t count) {
    if (args.size() != count) {
        throw AppError("SYNTAX");
    }
}

bool is_int_token(const std::string &tok) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (std::size_t index = start; index < tok.size(); ++index) {
        if (tok[index] < '0' || tok[index] > '9') {
            return false;
        }
    }
    return true;
}

long long parse_int_token(const std::string &tok, long long low, long long high) {
    if (!is_int_token(tok)) {
        throw AppError("ARG");
    }
    long long value = 0;
    try {
        value = std::stoll(tok);
    } catch (const std::exception &) {
        throw AppError("RANGE");
    }
    if (value < low || value > high) {
        throw AppError("RANGE");
    }
    return value;
}

std::string validate_id(const std::string &tok) {
    if (tok.empty() || tok.size() > 24) {
        throw AppError("ID");
    }
    for (std::size_t index = 0; index < tok.size(); ++index) {
        char ch = tok[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
                  ch == '_' || ch == '-';
        if (!ok) {
            throw AppError("ID");
        }
    }
    return tok;
}

static bool format_known(const std::string &upper) {
    return upper == "DOCX" || upper == "PDF" || upper == "XLSX" || upper == "CSV" ||
           upper == "PPTX" || upper == "PNG" || upper == "JPG" || upper == "TXT";
}

std::string parse_format(const std::string &tok) {
    std::string upper = to_upper(tok);
    if (!format_known(upper)) {
        throw AppError("FORMAT");
    }
    return upper;
}

void resolve_conversion(const std::string &src_tok, const std::string &dst_tok,
                        std::string &out_src, std::string &out_dst) {
    out_src = parse_format(src_tok);
    out_dst = parse_format(dst_tok);
    if (out_src == out_dst) {
        throw AppError("SAME");
    }
    if (base_cost(out_src, out_dst) < 0) {
        throw AppError("UNSUPPORTED");
    }
}

long long cost_of(const std::string &src, const std::string &dst,
                  long long nbytes, long long pages) {
    long long base = base_cost(src, dst);
    long long size_part = nbytes / 4096;
    long long page_part = pages * 7;
    return base + size_part + page_part;
}

long long quality_of(const std::string &dst, long long nbytes) {
    long long penalty = loss_penalty(dst);
    if (nbytes > 5000000) {
        penalty += 4;
    }
    long long score = 100 - penalty;
    return score < 0 ? 0 : score;
}

}  // namespace app
