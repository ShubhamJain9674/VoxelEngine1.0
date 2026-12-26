#pragma once

#include "utility.h"



class Texture
{

public:

	Texture(const char* source);

	bool Load();

	void Use();

private:

	uint32_t _textureID{ 0 };

	int _width{0};
	int _height{0};
	int _bitDepth{0};

	const char* _source;
};




// Texture ID in texure atlas.
struct BlockTextureID
{
	uint16_t top{0};
	uint16_t bottom{0};
	uint16_t side{0};
};


struct BlockTextureData
{
	std::string name;
	float coordx{ 0.0f };
	float coordy{ 0.0f };

	float width{ 0.0f };
	float height{ 0.0f };
};

struct TextureUVBound
{
	float lower_u{ 0.0f };
	float upper_u{ 1.0f };
	float lower_v{ 0.0f };
	float upper_v{ 1.0f };
};