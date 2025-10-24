#include "../controllers_File.h"

using namespace controllers;

// Add definition of your processing function here
void FileController::serveFile(const HttpRequestPtr & req,
           std::function<void(const HttpResponsePtr &)> &&callback,
           const std::string &fileName) 
{
    // Sigurno normalizuj putanju i spreči directory traversal
    namespace fs = std::filesystem;
    // Bazni direktorijum sa koga služimo fajlove (Windows E: disk)
    fs::path requestedPath = fs::path(fileName);

    // Ukloni potencijalne backslash-eve i normalizuj
    requestedPath = requestedPath.lexically_normal();

    // Spoji sa baznim direktorijumom
    fs::path fullPath = utilities::FileUtility::getPath(fileName);



    // Dozvoljene ekstenzije i MIME tipovi (samo slike i mp4)
    std::string ext = fullPath.extension().string();
    for (auto &c : ext) c = static_cast<char>(::tolower(static_cast<unsigned char>(c)));

    std::string contentType;
    if (ext == ".jpg" || ext == ".jpeg")
        contentType = "image/jpeg";
    else if (ext == ".png")
        contentType = "image/png";
    else if (ext == ".gif")
        contentType = "image/gif";
    else if (ext == ".webp")
        contentType = "image/webp";
    else if (ext == ".svg")
        contentType = "image/svg+xml";
    else if (ext == ".mp4")
        contentType = "video/mp4";

    if (contentType.empty())
    {
        // Nije dozvoljen tip
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k415UnsupportedMediaType);
        resp->setBody("Unsupported Media Type");
        callback(resp);
        return;
    }

    // Izmeri veličinu fajla i dodaj debug zaglavlja
    std::uintmax_t fileSize = 0;
    std::error_code szec;
    fileSize = fs::file_size(fullPath, szec);
    if (szec)
    {
        // ako ne možemo da izmerimo veličinu, vratimo 500
        auto r = HttpResponse::newHttpResponse();
        r->setStatusCode(k500InternalServerError);
        r->setBody("Failed to stat file");
        callback(r);
        return;
    }

    std::string range = req->getHeader("Range");

    int begin = 0;
    int size = fileSize;
    if(!range.empty())
    {
        // extract the byte range "start-end" or "start-"
        range = range.substr(range.find('=') + 1);
        auto dashPos = range.find('-');
        std::string beginStr = (dashPos == std::string::npos) ? range : range.substr(0, dashPos);
        try {
            begin = std::stoi(beginStr);
            if (begin < 0) begin = 0;
        } catch (...) {
            // on parse error, fall back to 0
            begin = 0;
        }

        std::string endRange = ((dashPos == std::string::npos) ? "" : range.substr(dashPos + 1, range.size() - dashPos - 1));
        try{
            size = std::stoi(endRange) - begin;
            if(size<=  0)
            {
                size = 262144;
            }
        }
        catch(...)
        {
            size = 262144;
        }

        if(begin+size>=fileSize)
            size = fileSize - begin - 1;
    }

    auto resp = HttpResponse::newFileResponse(fullPath.string(),begin,size,false);

    resp->addHeader("Accept-Ranges", "bytes");
    resp->addHeader("Content-Range", "bytes " + std::to_string(begin) + "-" + std::to_string(fileSize-1) + "/" + std::to_string(fileSize));
    //resp->addHeader("Content-Length", std::to_string(fileSize - begin));
    resp->addHeader("Keep-Alive", "timeout=60");
    // inline prikaz za slike/video u browseru
    resp->addHeader("Content-Disposition", "attachment; filename=\""+fileName+"\"");
    // Log server-side info (Drogon logging)
    LOG_DEBUG << "Serving file: " << fullPath.string() << " size=" << fileSize;
    callback(resp);
}

void FileController::saveTimeStamp(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_TEXT_PLAIN);

    try
    {
        std::string username = req->getHeader("username");
        std::string fileName = req->getParameter("fileName");
        std::string timeStamp = req->getParameter("timeStamp");

    // Postgres parameter binding doesn't work inside anonymous DO blocks; call the function directly
    // Prefer SELECT public.savewatchingtime($1,$2,$3) or CALL if it's a stored procedure
    std::string querry = "SELECT public.savewatchingtime($1,$2,$3)";
    drogon::app().getDbClient("default")->execSqlSync(querry, username, timeStamp, fileName.substr(0,fileName.find_last_of('.')));
        res->setStatusCode(k200OK);
    }
    catch(const std::exception&e)
    {
        std::cout << e.what() << std::endl;
        res->setBody(e.what());
    }

    callback(res);
}