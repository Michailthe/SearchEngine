#include "ConverterJSON.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

bool ConverterJSON::FileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

std::string ConverterJSON::ReadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << path << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void ConverterJSON::WriteFile(const std::string& path, const std::string& content) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot write to file " << path << std::endl;
        return;
    }
    file << content;
    file.close();
}

std::string ConverterJSON::GetJsonValue(const std::string& json, const std::string& key) {
    std::string search_key = "\"" + key + "\"";
    size_t key_pos = json.find(search_key);
    if (key_pos == std::string::npos) return "";

    size_t colon_pos = json.find(':', key_pos);
    if (colon_pos == std::string::npos) return "";

    size_t value_start = json.find_first_not_of(" \t\n\r", colon_pos + 1);
    if (value_start == std::string::npos) return "";

    if (json[value_start] == '"') {
        size_t value_end = json.find('"', value_start + 1);
        if (value_end == std::string::npos) return "";
        return json.substr(value_start + 1, value_end - value_start - 1);
    }

    size_t value_end = json.find_first_of(",}\n\r", value_start);
    if (value_end == std::string::npos) value_end = json.length();
    std::string value = json.substr(value_start, value_end - value_start);
    size_t last_non_space = value.find_last_not_of(" \t\n\r");
    if (last_non_space != std::string::npos) {
        value = value.substr(0, last_non_space + 1);
    }
    return value;
}

std::vector<std::string> ConverterJSON::GetJsonArray(const std::string& json, const std::string& key) {
    std::vector<std::string> result;
    std::string search_key = "\"" + key + "\"";
    size_t key_pos = json.find(search_key);
    if (key_pos == std::string::npos) return result;

    size_t array_start = json.find('[', key_pos);
    if (array_start == std::string::npos) return result;

    size_t array_end = json.find(']', array_start);
    if (array_end == std::string::npos) return result;

    std::string content = json.substr(array_start + 1, array_end - array_start - 1);
    size_t pos = 0;

    while (pos < content.length()) {
        pos = content.find_first_not_of(" \t\n\r,", pos);
        if (pos == std::string::npos) break;

        if (content[pos] == '"') {
            size_t end = content.find('"', pos + 1);
            if (end == std::string::npos) break;
            result.push_back(content.substr(pos + 1, end - pos - 1));
            pos = end + 1;
        } else {
            size_t end = content.find_first_of(",]", pos);
            if (end == std::string::npos) end = content.length();
            std::string val = content.substr(pos, end - pos);
            result.push_back(val);
            pos = end + 1;
        }
    }
    return result;
}

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    std::vector<std::string> documents;
    if (!FileExists(config_path)) {
        std::cerr << "Error: config file is missing: " << config_path << std::endl;
        return documents;
    }
    std::string config_content = ReadFile(config_path);
    auto file_paths = GetJsonArray(config_content, "files");
    for (const auto& file_path : file_paths) {
        if (FileExists(file_path)) {
            documents.push_back(ReadFile(file_path));
        } else {
            std::cerr << "Warning: Document file not found: " << file_path << std::endl;
            documents.push_back("");
        }
    }
    return documents;
}

int ConverterJSON::GetResponsesLimit() {
    if (!FileExists(config_path)) return 5;
    std::string config_content = ReadFile(config_path);
    std::string val = GetJsonValue(config_content, "max_responses");
    if (val.empty()) return 5;
    try {
        return std::stoi(val);
    } catch (...) {
        return 5;
    }
}

std::vector<std::string> ConverterJSON::GetRequests() {
    std::vector<std::string> requests;
    if (!FileExists(requests_path)) {
        std::cerr << "Error: requests file is missing: " << requests_path << std::endl;
        return requests;
    }
    std::string content = ReadFile(requests_path);
    return GetJsonArray(content, "requests");
}

void ConverterJSON::putAnswers(const std::vector<std::vector<RelativeIndex>>& answers) {
    std::stringstream out;
    out << "{\n  \"answers\": {\n";
    for (size_t i = 0; i < answers.size(); ++i) {
        out << "    \"request" << std::setfill('0') << std::setw(3) << (i + 1) << "\": ";
        if (answers[i].empty()) {
            out << "{\n      \"result\": false\n    }";
        } else if (answers[i].size() == 1) {
            out << "{\n      \"result\": true,\n"
                << "      \"docid\": " << answers[i][0].doc_id << ",\n"
                << "      \"rank\": " << std::fixed << std::setprecision(3) << answers[i][0].rank << "\n    }";
        } else {
            out << "{\n      \"result\": true,\n      \"relevance\": [\n";
            for (size_t j = 0; j < answers[i].size(); ++j) {
                out << "        {\n"
                    << "          \"docid\": " << answers[i][j].doc_id << ",\n"
                    << "          \"rank\": " << std::fixed << std::setprecision(3) << answers[i][j].rank << "\n        }";
                if (j < answers[i].size() - 1) out << ",";
                out << "\n";
            }
            out << "      ]\n    }";
        }
        if (i < answers.size() - 1) out << ",";
        out << "\n";
    }
    out << "  }\n}\n";
    WriteFile(answers_path, out.str());
    std::cout << "Results saved to " << answers_path << std::endl;
}

std::string ConverterJSON::GetApplicationName() {
    if (!FileExists(config_path)) return "SearchEngine";
    std::string config_content = ReadFile(config_path);
    std::string name = GetJsonValue(config_content, "name");
    return name.empty() ? "SearchEngine" : name;
}

std::string ConverterJSON::GetApplicationVersion() {
    if (!FileExists(config_path)) return "1.0";
    std::string config_content = ReadFile(config_path);
    std::string version = GetJsonValue(config_content, "version");
    return version.empty() ? "1.0" : version;
}
