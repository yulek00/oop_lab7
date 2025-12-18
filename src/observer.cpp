#include "observer.h"
#include <iostream>
#include <fstream>
#include <string>
#include <mutex>

extern std::mutex cout_mutex;

void ConsoleObserver::onKill(const KillEvent& e) {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << "\033[1;31m" 
              << NpcTypeToString(e.killerType) << " \"" << e.killerName
              << "\" killed "
              << NpcTypeToString(e.victimType) << " \"" << e.victimName << "\""
              << "\033[0m\n";
}

FileObserver::FileObserver(const std::string& path) : path_(path) {
    file_stream_.open(path_, std::ios::app);
    if (!file_stream_.is_open()) {
        std::cerr << "ERROR: Failed to open log file: " << path_ << std::endl;
    }
}

FileObserver::~FileObserver() {
    if (file_stream_.is_open()) {
        file_stream_.close();
    }
}

void FileObserver::onKill(const KillEvent& e) {
    if (!file_stream_.is_open()) {
        file_stream_.open(path_, std::ios::app);
    }
    
    if (file_stream_.is_open()) {
        file_stream_ << NpcTypeToString(e.killerType) << " \"" << e.killerName
                     << "\" killed "
                     << NpcTypeToString(e.victimType) << " \"" << e.victimName << "\"\n";
        file_stream_.flush();
    }
}