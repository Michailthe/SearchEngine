#pragma once
#include "SearchServer.h"
#include <vector>
#include <string>

class ConverterJSON {
public:
    std::vector<std::string> GetTextDocuments();
    int GetResponsesLimit();
    std::vector<std::string> GetRequests();
    void putAnswers(const std::vector<std::vector<RelativeIndex>>& answers);
    std::string GetApplicationName();
    std::string GetApplicationVersion();

private:
    std::string config_path = "config.json";
    std::string requests_path = "requests.json";
    std::string answers_path = "answers.json";

    bool FileExists(const std::string& path);
    std::string ReadFile(const std::string& path);
    void WriteFile(const std::string& path, const std::string& content);
    std::string GetJsonValue(const std::string& json, const std::string& key);
    std::vector<std::string> GetJsonArray(const std::string& json, const std::string& key);
};
