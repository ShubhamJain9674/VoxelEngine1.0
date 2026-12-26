#include "filehandling.h"

#include <fstream>
#include <filesystem>

#include <windows.h>


#define STB_IMAGE_IMPLEMENTATION
#include <STB/stb_image.h>


#include "texture.h"


namespace fs = std::filesystem;

std::string FileManager::GetExecutablePath() {

#ifdef _WIN32

    char buffer[MAX_PATH];
    DWORD len = GetModuleFileNameA(NULL, buffer, MAX_PATH);
    if (len == 0) {
        throw std::runtime_error("Failed to get executable path (Windows)");
    }
    return std::string(buffer, len);

#elif __APPLE__

    std::cout << "who uses apple!" << std::endl;
    throw std::runtime_error("Unsupported platform");
#elif __linux__
    /*
    char buffer[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (len == -1) {
        throw std::runtime_error("Failed to get executable path (Linux)");
    }

    buffer[len] = '\0';
    return fs::path(buffer);
    */

    std::cout << "Unsupported platform" << std::endl;
    throw std::runtime_error("Unsupported platform");

#else
#error Unsupported platform
    throw std::runtime_error("Unsupported platform");
#endif

}


bool FileManager::ReadShaderFile(const char* source, std::string& content)
{
    

    fs::path exePath = fs::absolute(GetExecutablePath()).parent_path();
    
    exePath = exePath / source;

    std::ifstream f(exePath);

    if (!f.is_open())
    {
        std::cout << "SHADER ERROR : Failed to open : "
                    << source << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(f, line))
    {
        content += (line + "\n");
    }
    
    return true;
}

/*
*loads a single texture file.
* Doesnt manage atlas because no time right now
* returns NULL if invalid.
*/
unsigned char* FileManager::LoadTexture(const char* source, int* width, int* height, int* bitDepth, int desiredNoOfChannels)
{
    fs::path filepath = fs::absolute(GetExecutablePath()).parent_path();
    filepath = filepath / source;


    const std::string pathString = filepath.string();

    stbi_set_flip_vertically_on_load(true);
    unsigned char* texData = stbi_load(pathString.c_str(), width, height, bitDepth, desiredNoOfChannels);

    if (!texData)
    {
        std::cout << "Failed to find Texture file : "
                  << source  << std::endl;
    }

    return texData;
}


void FileManager::FreeTexture(unsigned char* source)
{
    if (source)
    {
        stbi_image_free(source);
    }
}

void FileManager::LoadBlocksData(std::unordered_map<std::string, uint16_t>& BlockDataMap)
{
    const char* source = "assets/blocks.conf";
    fs::path filepath = fs::absolute(GetExecutablePath()).parent_path();
    filepath = filepath / source;

    std::ifstream file(filepath);

    if (!file.is_open())
    {
        std::cout << "CONF FILE ERROR : Failed to open : "
            << source << std::endl;

        throw std::runtime_error("CONF FILE ERROR : Failed to open assets/blocks.conf");
    }

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        size_t separator = line.find(':');

        if (separator == std::string::npos)
            continue;

        std::string name = line.substr(0,separator);
        std::string id = line.substr(separator + 1);


        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);

        BlockDataMap[name] = static_cast<uint16_t>(std::stoi(id));
    }
    

   
}


internal bool GetAtlasData(std::ifstream& file, float& atlasWidth, float& atlasHeight)
{
    std::string line;
    while (std::getline(file,line))
    {
        
        bool skipCond = (line.find('#') != std::string::npos) || line.empty();

        if (skipCond)
            continue;

        if (line.find(':') != std::string::npos)
        {
            throw std::runtime_error("ERROR : Atlas data not at top in conf file.");
            return false;
        }


        size_t separator = line.find('-');

        std::string data = line.substr(separator + 1);
        data.erase(0, data.find_first_not_of(" \t"));

        size_t delimeterPos;
        size_t start = 0;

        delimeterPos = data.find(',', start);


        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        atlasWidth = std::stof(data.substr(start, delimeterPos - start));

        atlasHeight = std::stof(data.substr(delimeterPos + 1));

        return true;

    }

    return false;
}

/*
*Parses textures.conf file 
*Parser is simple for a controlled setup and will fail if the conf file syntax is incorrect.
*/
void FileManager::LoadTextureData(std::unordered_map<uint16_t, BlockTextureData>& TexDataMap,
                                 float& atlasWidth, float& atlasHeight
    )
{
    const char* source = "assets/textures.conf";

    fs::path filepath = fs::absolute(GetExecutablePath()).parent_path();
    filepath = filepath / source;

    std::ifstream file(filepath);

    if (!file.is_open())
    {
        std::cout << "CONF FILE ERROR : Failed to open : "
            << source << std::endl;

        throw std::runtime_error("CONF FILE ERROR : Failed to open assets/textures.conf");
    }


    std::string line;

    if (!GetAtlasData(file, atlasWidth, atlasHeight))
    {
        throw std::runtime_error("CONF FILE ERROR: Missing atlas data in assets / textures.conf");
    }


    while (std::getline(file, line))
    {

        size_t separator = line.find(':');

        bool skipCond = (line.find('#') != std::string::npos) ||
                        line.empty() ||
                        (separator == std::string::npos)
                        || line.find('-') != std::string::npos;

        if(skipCond)
            continue;

        std::string id = line.substr(0, separator);
        std::string data = line.substr(separator + 1);

        size_t delimeterPos;
        size_t start = 0;

        delimeterPos = data.find(',', start);


        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        std::string name = data.substr(start, delimeterPos - start);
        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);

        start = delimeterPos + 1;
        delimeterPos = data.find(',', start);


        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        std::string x = data.substr(start, delimeterPos - start);

        start = delimeterPos + 1;
        delimeterPos = data.find(',', start);


        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        std::string y = data.substr(start, delimeterPos - start);

        start = delimeterPos + 1;
        delimeterPos = data.find(',', start);


        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        std::string w = data.substr(start, delimeterPos - start);
        start = delimeterPos + 1;


        std::string h = data.substr(start);

        TexDataMap[static_cast<uint16_t>(std::stoi(id))] = BlockTextureData{
            name,
            std::stof(x),
            std::stof(y),
            std::stof(w),
            std::stof(h)
        };



    }


}


/*
*Parses block_tex_map.conf file
*Parser is simple for a controlled setup and will fail if the conf file syntax is incorrect.
*Should be called after Loading textures.conf and blocks.conf.
*/
void FileManager::LoadBlockTextureMappingData(std::unordered_map<uint16_t, BlockTextureID>& BlockTextureMap,
                                        const std::unordered_map<std::string, uint16_t>& blocks)
{
    const char* source = "assets/block_tex_map.conf";

    fs::path filepath = fs::absolute(GetExecutablePath()).parent_path();
    filepath = filepath / source;

    std::ifstream file(filepath);

    if (!file.is_open())
    {
        std::cout << "CONF FILE ERROR : Failed to open : "
            << source << std::endl;

        throw std::runtime_error("CONF FILE ERROR : Failed to open assets/block_tex_map.conf");
    }


    std::string line;

    while (std::getline(file, line))
    {
        size_t separator = line.find(':');

        bool skipCond = (line.find('#') != std::string::npos) ||
            line.empty() ||
            (separator == std::string::npos);

        if (skipCond)
            continue;
        
        std::string name = line.substr(0, separator);
        std::string data = line.substr(separator + 1);

        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);

        if (blocks.find(name) == blocks.end())
        {
            throw std::runtime_error("Block not found in block list");
        }
        
        uint16_t id = blocks.at(name);
        
        // clean any trailing whitespace in data
        data.erase(0, name.find_first_not_of(" \t"));

        // data processing:-
        BlockTextureID TextureIds;
        size_t delimeterPos;
        size_t start = 0;

        delimeterPos = data.find(',', start);


        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        
        TextureIds.top = static_cast<uint16_t>(std::stoi(data.substr(start, delimeterPos - start)));
        start = delimeterPos + 1;

        delimeterPos = data.find(',', start);

        if (delimeterPos == std::string::npos)
            throw std::runtime_error("Error in conf file : textures.conf");

        TextureIds.side = static_cast<uint16_t>(std::stoi(data.substr(start, delimeterPos - start)));
        start = delimeterPos + 1;

        TextureIds.bottom = static_cast<uint16_t>(std::stoi(data.substr(start)));

        BlockTextureMap[id] = TextureIds;
    }

}

