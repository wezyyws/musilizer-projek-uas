#include "FileManager.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace Musilizer {

namespace {

std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;

    while (std::getline(stream, part, delimiter)) {
        parts.push_back(part);
    }

    return parts;
}

} // namespace

FileManager::FileManager(std::string filePath) : path(std::move(filePath)) {}

void FileManager::save(const Library& library) const {
    std::filesystem::path filePath(path);
    if (filePath.has_parent_path()) {
        std::filesystem::create_directories(filePath.parent_path());
    }

    std::ofstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open data file for writing");
    }

    for (const Song& song : library.listSongs()) {
        file << serializeSong(song) << '\n';
    }
}

void FileManager::load(Library& library) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open data file for reading");
    }

    Library loaded;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        try {
            loaded.addSong(deserializeSong(line));
        } catch (const std::exception& error) {
            throw std::runtime_error("Invalid song data at line " + std::to_string(lineNumber) + ": " + error.what());
        }
    }

    library.clear();
    for (const Song& song : loaded.listSongs()) {
        library.addSong(song);
    }
}

std::string FileManager::serializeSong(const Song& song) {
    return std::to_string(song.id) + "|" +
           song.title + "|" +
           song.artist + "|" +
           song.genre + "|" +
           std::to_string(song.duration) + "|" +
           std::to_string(song.priority);
}

Song FileManager::deserializeSong(const std::string& line) {
    std::vector<std::string> parts = split(line, '|');
    if (parts.size() != 6) {
        throw std::invalid_argument("Expected 6 fields");
    }

    return Song(
        std::stoi(parts[0]),
        parts[1],
        parts[2],
        parts[3],
        std::stoi(parts[4]),
        std::stoi(parts[5])
    );
}

} // namespace Musilizer
