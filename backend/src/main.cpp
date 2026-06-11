#include "FileManager.h"
#include "Library.h"
#include "Song.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

const std::string DATA_FILE = "data/songs.txt";

std::string escapeJson(const std::string& value) {
    std::string escaped;
    for (char ch : value) {
        switch (ch) {
            case '"':
                escaped += "\\\"";
                break;
            case '\\':
                escaped += "\\\\";
                break;
            case '\n':
                escaped += "\\n";
                break;
            case '\r':
                escaped += "\\r";
                break;
            case '\t':
                escaped += "\\t";
                break;
            default:
                escaped += ch;
                break;
        }
    }
    return escaped;
}

std::string songToJson(const Musilizer::Song& song) {
    return "{\"id\":" + std::to_string(song.id) +
           ",\"title\":\"" + escapeJson(song.title) +
           "\",\"artist\":\"" + escapeJson(song.artist) +
           "\",\"genre\":\"" + escapeJson(song.genre) +
           "\",\"duration\":" + std::to_string(song.duration) +
           ",\"priority\":" + std::to_string(song.priority) +
           "}";
}

std::string songsToJson(const std::vector<Musilizer::Song>& songs) {
    std::string json = "[";
    for (std::size_t i = 0; i < songs.size(); ++i) {
        if (i > 0) {
            json += ",";
        }
        json += songToJson(songs[i]);
    }
    json += "]";
    return json;
}

void printSuccess(const std::string& message, const std::string& extra = "") {
    std::cout << "{\"success\":true,\"message\":\"" << escapeJson(message) << "\"";
    if (!extra.empty()) {
        std::cout << "," << extra;
    }
    std::cout << "}" << std::endl;
}

void printError(const std::string& message) {
    std::cout << "{\"success\":false,\"error\":\"" << escapeJson(message) << "\"}" << std::endl;
}

int parseInt(const std::string& value, const std::string& fieldName) {
    try {
        std::size_t consumed = 0;
        int number = std::stoi(value, &consumed);
        if (consumed != value.size()) {
            throw std::invalid_argument("Trailing characters");
        }
        return number;
    } catch (const std::exception&) {
        throw std::invalid_argument(fieldName + " must be a valid integer");
    }
}

void validateTextField(const std::string& value, const std::string& fieldName) {
    if (value.empty()) {
        throw std::invalid_argument(fieldName + " is required");
    }
    if (value.find('|') != std::string::npos) {
        throw std::invalid_argument(fieldName + " cannot contain '|'");
    }
}

Musilizer::Song parseSongArgs(int argc, char* argv[]) {
    if (argc != 8) {
        throw std::invalid_argument("Usage: musilizer_backend add <id> <title> <artist> <genre> <duration> <priority>");
    }

    std::string title = argv[3];
    std::string artist = argv[4];
    std::string genre = argv[5];

    validateTextField(title, "title");
    validateTextField(artist, "artist");
    validateTextField(genre, "genre");

    return Musilizer::Song(
        parseInt(argv[2], "id"),
        title,
        artist,
        genre,
        parseInt(argv[6], "duration"),
        parseInt(argv[7], "priority")
    );
}

void loadIfAvailable(Musilizer::FileManager& fileManager, Musilizer::Library& library) {
    if (std::filesystem::exists(DATA_FILE)) {
        fileManager.load(library);
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            throw std::invalid_argument("Command is required");
        }

        std::string command = argv[1];
        Musilizer::Library library;
        Musilizer::FileManager fileManager(DATA_FILE);

        if (command != "load") {
            loadIfAvailable(fileManager, library);
        }

        if (command == "list") {
            printSuccess("Songs listed", "\"songs\":" + songsToJson(library.listSongs()));
        } else if (command == "add") {
            Musilizer::Song song = parseSongArgs(argc, argv);
            library.addSong(song);
            fileManager.save(library);
            printSuccess("Song added", "\"song\":" + songToJson(song));
        } else if (command == "delete") {
            if (argc != 3) {
                throw std::invalid_argument("Usage: musilizer_backend delete <id>");
            }

            int id = parseInt(argv[2], "id");
            bool deleted = library.deleteSong(id);
            if (!deleted) {
                throw std::runtime_error("Song not found");
            }
            fileManager.save(library);
            printSuccess("Song deleted", "\"id\":" + std::to_string(id));
        } else if (command == "search") {
            if (argc != 3) {
                throw std::invalid_argument("Usage: musilizer_backend search <keyword>");
            }

            Musilizer::Song* result = library.searchSong(argv[2]);
            if (result == nullptr) {
                printSuccess("Song not found", "\"song\":null");
            } else {
                printSuccess("Song found", "\"song\":" + songToJson(*result));
            }
        } else if (command == "save") {
            fileManager.save(library);
            printSuccess("Library saved");
        } else if (command == "load") {
            fileManager.load(library);
            printSuccess("Library loaded", "\"songs\":" + songsToJson(library.listSongs()));
        } else {
            throw std::invalid_argument("Unknown command: " + command);
        }

        return 0;
    } catch (const std::exception& error) {
        printError(error.what());
        return 1;
    }
}
