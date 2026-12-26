#pragma once


#include <iostream>
#include <string>
#include <unordered_map>

struct BlockTextureData;
struct BlockTextureID;

namespace FileManager
{

	std::string GetExecutablePath();

	bool ReadShaderFile(const char* source, std::string& content);

	unsigned char* LoadTexture(const char* source,
						int* width, int* height,
						int* bitDepth, int desiredNoOfChannels);

	void FreeTexture(unsigned char* data);


	void LoadBlocksData(std::unordered_map<std::string,uint16_t>& BlockDataMap);

	void LoadTextureData(std::unordered_map<uint16_t, BlockTextureData>& 
		TexDataMap,float& atlasWidth,float& atlasHeight);

	void LoadBlockTextureMappingData(std::unordered_map<uint16_t, BlockTextureID>& BlockTextureMap,
								const std::unordered_map<std::string, uint16_t>& blocks);
	
}