#pragma once
#include <string>
#include <vector>

// Minimal CSV helper shared by every repository (Persons 1-4 can reuse it).
namespace csv {

using Row = std::vector<std::string>;

// Quotes a field when needed and flattens line breaks.
std::string escape(const std::string& field);
std::string joinRow(const Row& row);
Row parseRow(const std::string& line);

// Reads all data rows (header and blank lines skipped). A missing file
// yields an empty list, so a first run needs no setup.
std::vector<Row> readFile(const std::string& path);

// Rewrites the whole file safely (temp file + rename). Creates parent folders.
bool writeFile(const std::string& path, const Row& header,
               const std::vector<Row>& rows);

}  // namespace csv
