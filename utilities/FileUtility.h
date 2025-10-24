#ifndef FILEUTILITY_H
#define FILEUTILITY_H

#include <iostream>
#include <filesystem>
#include <drogon/drogon.h>
#include <drogon/utils/Utilities.h>

namespace utilities{
    class FileUtility{

    private:
        static bool t;
        static std::string path;
        static std::string pathTmp;
        static const std::vector<std::string> videoExtensions;

    public:
        static void setPath(const std::string &path);

        static std::string saveFile(const drogon::HttpFile& file);

        static std::string getPath(const std::string &fileName);

        static void deleteFile(const std::string &fileName);
    };
};

#endif