#include "../FileUtility.h"

using namespace utilities;

const std::vector<std::string> FileUtility::videoExtensions = {"mov", "avi", "wmv", "mkv", "webm", "flv", "ogm", "mpg", "mpeg", "ogv", "m4v"};


bool FileUtility::t = false;
std::string FileUtility::path{};
std::string FileUtility::pathTmp{};

void FileUtility::setPath(const std::string& path)
{
    if(!t)
    {
        t = true;
        std::filesystem::path p = path;
        FileUtility::path = p.parent_path().string();
        FileUtility::pathTmp = path;
    }
}

std::string FileUtility::saveFile(const drogon::HttpFile& file)
{
    try
    {
        std::string fileName;

        std::cout<<"\033[34mSaving file: "<<file.getFileName()<<"\033[0m"<<std::endl;
        
        std::string extension = file.getFileName().substr(file.getFileName().find_last_of('.') + 1);

        if(std::find(videoExtensions.begin(),videoExtensions.end(),extension)!=videoExtensions.end())
        {
            //fajl je video i nije .mp4
            std::filesystem::path dst = pathTmp;
            std::string mp4FileName = drogon::utils::getUuid();
            fileName = mp4FileName + "." + extension;
            dst /= fileName;
            std::error_code ec;
            file.saveAs(dst.string());
            std::cout << "\033[32mFile saved as (temp): " << dst.string() << "\033[0m" << std::endl;

            mp4FileName += ".mp4";
            std::filesystem::path finalDst = path;
            finalDst /= mp4FileName;

            std::string ffmpegCmd = "./exe/ffmpeg -i \"" + dst.string() + "\" -c:v libx264 -preset fast -crf 22 -c:a aac -b:a 128k \"" + finalDst.string() + "\" -y";;
            std::cout << "\033[33mConverting to mp4 with command: " << ffmpegCmd << "\033[0m" << std::endl;
            int ret = std::system(ffmpegCmd.c_str());
            if(ret != 0)
            {
                std::cout << "\033[31mError converting file to mp4. ffmpeg returned code: " << ret << "\033[0m" << std::endl;
                // delete the temp file
                std::filesystem::remove(dst, ec);
                return "";
            }
            else
            {
                std::cout << "\033[32mConversion successful, deleting temp file: " << dst.string() << "\033[0m" << std::endl;
                // delete the temp file
                std::filesystem::remove(dst, ec);
            }
            return mp4FileName;
        }

        std::filesystem::path dst = path;

        fileName = drogon::utils::getUuid()+"."+extension;

        dst /= fileName;

        std::error_code ec;
        file.saveAs(dst.string());
        std::cout << "\033[32mFile saved as: " << dst.string() << "\033[0m" << std::endl;
        return fileName;
    }
    catch(const std::exception& e)
    {
        std::cout << "\033[31mGreska pri cuvanju: " << e.what() << "\033[0m" << std::endl;
        return "";
    }
}

std::string FileUtility::getPath(const std::string& fileName)
{
    std::filesystem::path filePath = path;
    filePath /= fileName;

    std::cout << filePath << std::endl;

    if(std::filesystem::exists(filePath))
        return filePath.string();
    return "";
}

void FileUtility::deleteFile(const std::string &fileName)
{
    std::filesystem::path filePath = path;
    filePath /= fileName;

    std::cout <<"\033[31mDeleting file: "<< filePath << "\033[0m" << std::endl;
    std::error_code ec;
    if(std::filesystem::exists(filePath))
    {
        std::filesystem::remove(filePath, ec);
        if(ec)
        {
            std::cout << "Error deleting file " << filePath.string() << ": " << ec.message() << std::endl;
        }
        else
        {
            std::cout << "File deleted: " << filePath.string() << std::endl;
        }
    }
    else
    {
        std::cout << "File not found, cannot delete: " << filePath.string() << std::endl;
    }
}