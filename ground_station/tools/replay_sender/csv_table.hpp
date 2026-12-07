#pragma once
// csv_table.hpp: a minimal CSV reader for the Blue Raven logs.
//
// Reads the whole file into memory, then lets you pull out a column by its
// header name as numbers. Good enough for these files: plain comma-separated
// numbers, no quoted fields. (Hex fields like "8c5" read as 0; we don't use them.)

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace replay {

class CsvTable {
public:
    explicit CsvTable(const std::string& path) {
        std::ifstream file(path);
        if (!file) throw std::runtime_error("cannot open " + path);
        std::string line;
        if (!std::getline(file, line)) throw std::runtime_error("empty file " + path);
        header_ = split(line);
        while (std::getline(file, line)) {
            if (!line.empty()) rows_.push_back(split(line));
        }
    }

    std::size_t rows() const { return rows_.size(); }

    // All values in the column named `name`. If two columns share a name, the
    // first one wins.
    std::vector<double> column(const std::string& name) const {
        std::size_t index = header_.size();
        for (std::size_t i = 0; i < header_.size(); ++i) {
            if (header_[i] == name) {
                index = i;
                break;
            }
        }
        if (index == header_.size()) throw std::runtime_error("CSV has no column '" + name + "'");

        std::vector<double> values;
        values.reserve(rows_.size());
        for (const auto& row : rows_) {
            values.push_back(index < row.size() ? std::strtod(row[index].c_str(), nullptr) : 0.0);
        }
        return values;
    }

private:
    static std::vector<std::string> split(const std::string& line) {
        std::vector<std::string> cells;
        std::stringstream ss(line);
        std::string cell;
        while (std::getline(ss, cell, ',')) {
            if (!cell.empty() && cell.back() == '\r') cell.pop_back();  // Windows line endings
            cells.push_back(cell);
        }
        return cells;
    }

    std::vector<std::string> header_;
    std::vector<std::vector<std::string>> rows_;
};

}  // namespace replay
