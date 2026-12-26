#pragma once

#include "utility.h"


// testing
#include "shader.h"
#include "memory.h"
#include "texture.h"

#include <array>



// since there will be only one type of block this class is just for encapsulation.
// only one instance of Voxel should exist.
class Voxel
{

public:

	Voxel();
	~Voxel();

	
	bool Init();
	void DrawVoxel();


private:
	
	uint32_t _VAO{0};
	uint32_t _VBO{0};
	uint32_t _IBO{0};


	float _vertices[40] = {
	//   x      y      z      u       v
		-0.5f, -0.5f,  0.0f,  0.0f,  1.0f,     // bottom left.
		 0.5f, -0.5f,  0.0f,  1.0f,  1.0f,     // top left
		-0.5f,  0.5f,  0.0f,  0.0f,  0.0f,     // bottom right.
		 0.5f,  0.5f,  0.0f,  1.0f,  0.0f,     // top right

		-0.5f, -0.5f,  1.0f,  1.0f,  1.0f,     // z = 1 :- 
		 0.5f, -0.5f,  1.0f,  0.0f,  1.0f, 
		-0.5f,  0.5f,  1.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  1.0f,  0.0f,  0.0f
	};

	unsigned int _indices[36] =
	{
		0 , 2, 1,   1, 2, 3,   //front face
		4 , 5, 6,   5, 7, 6,   // middle left
		0 , 4, 2,   2, 4, 6,   // back face
		1 , 3, 5,   3, 7, 5,   // middle right
		2 , 6, 3,   3, 6, 7,   // top face
		0 , 1, 4,   1, 5, 4    // bottom face.
	};

	
};


//TODO: replace BlockType with BlockId;
using BlockId = uint16_t;
using TextureId = uint16_t;

enum class BlockType : uint8_t
{
	AIR,
	GRASS,
	COUNT
};

struct Block
{
	BlockType type;
	// other attrib
};


class BlockDataManager
{
public:
	BlockDataManager();
	~BlockDataManager();


	const BlockTextureID& GetTextureID(BlockType type)const;

	float GetAtlasWidth()const { return _atlasWidth; }
	float GetAtlasHeight()const { return _atlasHeight; }
	// this is assuming all texture are square of same dim .Doesnt make much sense.
	// TODO : harden this .Load from config .change the Datastructure.
	float GetTextureSize()const { return _textureSize; }

	// Temp
	void UseTexture()
	{
		_textureAtlas->Use();
	}

	void UseShader()
	{
		_shader->UseShader();
	}

	void UpdateUniformData(RenderData& renderData)
	{
		_shader->UpdateUniformData(renderData);
	}

private:


private:

	
	float _atlasWidth = { 256.0f }; // TODO : Init it from config.
	float _atlasHeight = { 16.0f }; // TODO : Init it from config.
	float _textureSize{ 16.0f };    // TODO : Init it from config.


	// Block Name : Block Id
	std::unordered_map<std::string, BlockId> _blocks;

	// texId : texData
	// Maps texture ID to texture data(name,x,y value for the texture in the texture atlas) 
	std::unordered_map<TextureId, BlockTextureData> _textureDataMap;

	
	// BlockId : TextureId
	std::unordered_map<BlockId, BlockTextureID> _textureIdMap;

	
	// array of structure containing texture IDs for a block. 
	BlockTextureID _textureIDList[static_cast<size_t>(BlockType::COUNT)];




	std::unique_ptr<Texture> _textureAtlas{ nullptr };

	// probably shift ownership to app.
	std::unique_ptr<Shader> _shader{ nullptr };


};



// TODO :-
// Chunking

/*
*  large array containing voxel type (air,dirt etc)
*  if the sides of voxel is exposed then its face is rendered.
*  if the geometry is not been generated before ,Geometry is generated.
*  if the geometry changes its marked dirty and regenerated later.
*/


#define DEFAULT_CHUNK_LENGTH 16   //x
#define DEFAULT_CHUNK_BREADTH 16  //y
#define DEFAULT_CHUNK_HEIGHT 16   //z

#define CALC_CHUNK_SIZE(X,Y,Z) ((X) * (Y) * (Z))

constexpr size_t CalculateChunkSize(size_t x, size_t y, size_t z) { return x * y * z;  }

#define DEFAULT_CHUNK_SIZE CALC_CHUNK_SIZE(DEFAULT_CHUNK_LENGTH,DEFAULT_CHUNK_BREADTH,DEFAULT_CHUNK_HEIGHT)

class Chunk
{

public:
	void GenerateGeometry();

	Chunk(const BlockDataManager& BlockData);
	Chunk(int x,int y,int z,size_t ChunkLength, size_t ChunkBreadth, size_t ChunkHeight, const BlockDataManager& BlockData);

	~Chunk();

	void Init();
	void Draw();

protected:
	
	void GetCoordFromPos(int block, int& x, int& y, int& z);
	int GetPosFromCoord(int x, int y, int z);

	bool IsAir(int x, int y, int z);
	void AddExposedFaceData(int x, int y, int z);

	void AddFrontFaceData(int x, int y, int z);
	void AddBackFaceData(int x,int y,int z);
	void AddLeftFaceData(int x, int y, int z);
	void AddRightFaceData(int x, int y, int z);
	void AddTopFaceData(int x, int y, int z);
	void AddBottomFaceData(int x, int y, int z);


	void GetSideUV(BlockType type,float& u_lower, float& u_upper, float& v_lower, float& v_upper);
	void GetTopUV(BlockType type,float& u_lower, float& u_upper, float& v_lower, float& v_upper);
	void GetBottomUV(BlockType type,float& u_lower, float& u_upper, float& v_lower, float& v_upper);



private:


	uint32_t _VAO{ 0 };
	uint32_t _VBO{ 0 };
	uint32_t _IBO{ 0 };


	// chunk data

	size_t _chunkLength{ DEFAULT_CHUNK_LENGTH };
	size_t _chunkBreadth{ DEFAULT_CHUNK_BREADTH };
	size_t _chunkHeight{ DEFAULT_CHUNK_HEIGHT };
	size_t _chunkSize{ DEFAULT_CHUNK_SIZE };
	

	int _x{ 0 };
	int _y{ 0 };
	int _z{ 0 };

	
	//TODO : preallocate _vertices,_indices to an estimated exposed faces to reduce realloc cost.
	const BlockDataManager& blockData;

	std::vector<float> _vertices;

	std::vector<unsigned int> _indices;

	std::vector<BlockType> _chunkData{ std::vector<BlockType>(_chunkSize, BlockType::GRASS) };

};


