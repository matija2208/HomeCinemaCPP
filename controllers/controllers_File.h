#pragma once
#include <drogon/HttpController.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include "../utilities/FileUtility.h"
using namespace drogon;

namespace controllers
{
class FileController : public HttpController<FileController>
{
public:
    METHOD_LIST_BEGIN
      ADD_METHOD_TO(FileController::serveFile,
                    "/api/files/{filePath:.*}",
                    Get);
      ADD_METHOD_TO(FileController::saveTimeStamp, "/api/files/saveTimeStamp", Post);
      METHOD_LIST_END

      void serveFile(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback, const std::string &fileName);
      void saveTimeStamp(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
};
}