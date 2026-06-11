#ifndef MUSILIZER_FILE_MANAGER_H
#define MUSILIZER_FILE_MANAGER_H

#include "Library.h"

#include <string>

namespace Musilizer {

class FileManager {
public:
    explicit FileManager(std::string filePath);

    void save(const Library& library) const;
    void load(Library& library) const;

private:
    std::string path;

    static std::string serializeSong(const Song& song);
    static Song deserializeSong(const std::string& line);
};

} // namespace Musilizer

#endif // MUSILIZER_FILE_MANAGER_H
