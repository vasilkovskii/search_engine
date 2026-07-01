//
// Created by vvs on 6/16/26.
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>

class ConverterJSON {
public:
    ConverterJSON(std::string configPath, std::string requestsPath, std::string answersPath);

    std::vector<std::string> GetTextDocuments();

    int GetResponsesLimit();

    std::vector<std::string> GetRequests();

    void putAnswers(std::vector<std::vector<std::pair<int, float>>> answers);

private:
    std::string _configFilePath;
    std::string _requestFilePath;
    std::string _answerFilePath;

    std::string generateRequestId(int index);
};

