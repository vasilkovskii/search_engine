//
// Created by vvs on 6/16/26.
//

#include "../include/ConverterJSON.h"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <filesystem>
#include <sstream>
#include <iomanip>

namespace fs = std::filesystem;

ConverterJSON::ConverterJSON(std::string configPath, std::string requestsPath, std::string answersPath)
    : _configFilePath(configPath), _requestFilePath(requestsPath), _answerFilePath(answersPath) {}

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    std::ifstream configFile(_configFilePath);
    if (!configFile.is_open()) {
        throw std::runtime_error("config file is missing");
    }
    std::cerr << "config file opened successfully" << std::endl;
    nlohmann::json configData;
    configFile >> configData;
    if (!configData.contains("config")) {
        throw std::runtime_error("config file is empty");
    }
    std::vector<std::string> paths = configData["files"].get<std::vector<std::string>>();
    std::vector<std::string> documents;
    for (auto& path : paths) {
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "File not found: " << path << std::endl;
            continue;
        }
        std::string str((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
        documents.push_back(str);
    }

    return documents;
}

int ConverterJSON::GetResponsesLimit() {
    std::ifstream configFile(_configFilePath);
    if (!configFile.is_open()) {
        throw std::runtime_error("config file is missing");
    }

    nlohmann::json configData;
    configFile >> configData;

    if (configData.contains("config") && 
        configData["config"].is_object() && 
        configData["config"].contains("max_responses")) {
        return configData["config"]["max_responses"].get<int>();
    }

    return 5;
}

std::vector<std::string> ConverterJSON::GetRequests() {
    std::ifstream reqFile(_requestFilePath);
    if (!reqFile.is_open()) {
        throw std::runtime_error("REQUEST file is missing");
    }
    nlohmann::json reqData;
    reqFile >> reqData;
    if (reqData.contains("requests")) {
        return reqData["requests"].get<std::vector<std::string>>();
    }
    return std::vector<std::string>();
}

std::string ConverterJSON::generateRequestId(int index) {
    std::ostringstream oss;

    int idNumber = index + 1;

    oss << "request"
        << std::setfill('0')
        << std::setw(3)
        << idNumber;

    return oss.str();
}

void ConverterJSON::putAnswers(std::vector<std::vector<std::pair<int,float>>> answers) {
    std::ofstream file(_answerFilePath);
    if (file.is_open()) {
        nlohmann::json root;
        root["answers"] = nlohmann::json::object();
        for (int i = 0; i < answers.size(); i++) {
            auto reqID= generateRequestId(i);
            root["answers"][reqID] = nlohmann::json::object();
            if (answers[i].size() > 0) {
                root["answers"][reqID]["result"]= "true";
                for (auto& answer : answers[i]) {
                    nlohmann::json currentJson;
                    currentJson["docid"] = answer.first;
                    currentJson["rank"] = answer.second;
                    root["answers"][reqID]["relevance"].push_back(currentJson);
                }

            }else root["answers"][reqID]["result"]= "false";
        }
        file << root.dump(4);
        file.close();
    }
}
