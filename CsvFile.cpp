#include "CsvFile.h"

#include <filesystem>
#include <fstream>

namespace csv {

std::string escape(const std::string& field) {
    std::string f = field;
    for (char& c : f) {
        if (c == '\n' || c == '\r') c = ' ';
    }
    if (f.find_first_of(",\"") == std::string::npos) return f;
    std::string out = "\"";
    for (char c : f) {
        if (c == '"') out += "\"\"";
        else out += c;
    }
    out += '"';
    return out;
}

std::string joinRow(const Row& row) {
    std::string line;
    for (size_t i = 0; i < row.size(); ++i) {
        if (i) line += ',';
        line += escape(row[i]);
    }
    return line;
}

Row parseRow(const std::string& line) {
    Row fields;
    std::string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    cur += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                cur += c;
            }
        } else if (c == '"') {
            inQuotes = true;
        } else if (c == ',') {
            fields.push_back(cur);
            cur.clear();
        } else if (c != '\r') {
            cur += c;
        }
    }
    fields.push_back(cur);
    return fields;
}

std::vector<Row> readFile(const std::string& path) {
    std::vector<Row> rows;
    std::ifstream in(path);
    if (!in) return rows;
    std::string line;
    bool first = true;
    while (std::getline(in, line)) {
        if (first) {  // header
            first = false;
            continue;
        }
        if (line.empty() || line == "\r") continue;
        rows.push_back(parseRow(line));
    }
    return rows;
}

bool writeFile(const std::string& path, const Row& header,
               const std::vector<Row>& rows) {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path p(path);
    if (p.has_parent_path()) fs::create_directories(p.parent_path(), ec);

    const std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        if (!out) return false;
        out << joinRow(header) << "\n";
        for (const auto& r : rows) out << joinRow(r) << "\n";
        if (!out) return false;
    }
    fs::rename(tmp, p, ec);
    return !ec;
}

}  // namespace csv
