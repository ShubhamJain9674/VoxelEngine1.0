#pragma once

#include "utility.h"


// testing
#include "shader.h"
#include "memory.h"
#include "texture.h"
#include "camera.h"

#include <array>

#include <FAST_NOISE_LITE/FastNoiseLite.h>


class WorldDataGenerator;
class ChunkManager;

struct Vec2Hash
{
	size_t operator()(const glm::vec2& v) const
	{
		size_t h1 = std::hash<float>{}(v.x);
		size_t h2 = std::hash<float>{}(v.y);

		return h1 ^ (h2 << 1);
	}
};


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





class BlockDataManager
{
public:
	BlockDataManager();
	~BlockDataManager();


	const BlockTextureID& GetTextureID(BlockId id)const;

	BlockId GetDefaultBlockID()const;

	TextureUVBound GetTextureUVBound(TextureId textureId)const;

	float GetAtlasWidth()const { return _atlasWidth; }
	float GetAtlasHeight()const { return _atlasHeight; }


	float GetTextureSize()const { return 16.0f; }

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


public:
	static const BlockId AIR{ 0 };

private:


private:

	
	float _atlasWidth{ 1.0f };
	float _atlasHeight{ 1.0f };


	// Block Name : Block Id
	std::unordered_map<std::string, BlockId> _blocks;

	// texId : texData
	// Maps texture ID to texture data(name,x,y value for the texture in the texture atlas) 
	std::unordered_map<TextureId, BlockTextureData> _textureDataMap;

	
	// BlockId : TextureId
	std::unordered_map<BlockId, BlockTextureID> _textureIdMap;

	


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


#define DEFAULT_CHUNK_LENGTH 24  //x
#define DEFAULT_CHUNK_BREADTH 24  //z
#define DEFAULT_CHUNK_HEIGHT 50  //y
#define DEFAULT_TERRAIN_HEIGHT_LIMIT 40
#define DEFAULT_SEA_LEVEL 30
#define DEFAULT_STONE_LEVEL 20


#define CALC_CHUNK_SIZE(X,Y,Z) ((X) * (Y) * (Z))

constexpr size_t CalculateChunkSize(size_t x, size_t y, size_t z) { return x * y * z;  }

#define DEFAULT_CHUNK_SIZE CALC_CHUNK_SIZE(DEFAULT_CHUNK_LENGTH,DEFAULT_CHUNK_BREADTH,DEFAULT_CHUNK_HEIGHT)





/*
* +X -> RIGHT
* +Y -> UP
* +Z -> TOWARDS THE PLAYER
*/

class Chunk
{

public:
	void GenerateGeometry();

	//Chunk(BlockDataManager& BlockData);
	Chunk(int x,int y,int z,BlockDataManager& BlockData);

	~Chunk();

	void Init();

	void DispatchData();
	
	void UpdateData(const WorldDataGenerator& WorldData,int ChunkX,int ChunkZ);

	void Draw(RenderData& renderData);


	glm::vec3 GetWorldCoords()const { return glm::vec3(_x, _y, _z); }
	glm::vec2 GetChunkCoords()const { return glm::vec2(_chunkX,_chunkZ); }
	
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



private:

	uint32_t _VAO{ 0 };
	uint32_t _VBO{ 0 };
	uint32_t _IBO{ 0 };



	//opengl buffer capacity - Initialized in init.
	size_t _vertexBufferCapacity{ 0 };
	size_t _indexBufferCapacity{ 0 };

	// chunk data

	
	int _chunkX{ 0 };
	int _chunkZ{ 0 };

	int _x{ 0 };
	int _y{ 0 };
	int _z{ 0 };

	
	//TODO : preallocate _vertices,_indices to an estimated exposed faces to reduce realloc cost.
	BlockDataManager& blockData;

	std::vector<float> _vertices;

	std::vector<unsigned int> _indices;

	std::vector<BlockId> _chunkData;

};







/*
* TODO :-
*Chunk Manager
* Stream chunkData
* Game conf have settings number of chunks(n) to be loaded at a time.
* Owns and mantains the n  chunks.Loads new chunk and unload old chunk.  
* loading and unloading calculated based on player position and render distance.
* Option for neighbouring chunk to check for geometry.
*/

enum ChunkState : uint8_t
{
	Active,
	InActive,
	Unloading
};



class ChunkManager
{

public:
	using ChunkId = int16_t;
	const int INVALID_ID = -1;


	ChunkManager(BlockDataManager& BlockData,
				const WorldDataGenerator& WorldData,
				const Camera& Player);

	// Uses Chunk Coordinates.
	void LoadChunk(int X, int Z);

	void UnLoadChunk(ChunkId Id);

	ChunkId GetInActiveChunk();

	void Draw(RenderData& renderData);

	void Update(double DeltaTime);

	// TODO
	// later shift this to config file
	static const size_t CHUNK_LENGTH{ DEFAULT_CHUNK_LENGTH };
	static const size_t CHUNK_BREADTH{ DEFAULT_CHUNK_BREADTH };
	static const size_t CHUNK_HEIGHT{ DEFAULT_CHUNK_HEIGHT };
	static const size_t CHUNK_SIZE{ DEFAULT_CHUNK_SIZE };
	

private:

	
	const BlockDataManager& _blockData;
	const WorldDataGenerator& _worldData;
	const Camera& _player;
	std::vector<std::unique_ptr<Chunk>> _chunkList;
	
	//ChunkId is the position of chunk in the ChunkList array.Therefore id starts from 0;
	std::vector<ChunkState> _chunkStateList;

	std::unordered_map<glm::vec2, ChunkId,Vec2Hash> _activeChunkMap;
	
	// can be made config var:-
	const int _renderDistanceInChunks{ 4 };
	size_t _totalChunkCount{1};

	

};



class WorldDataGenerator
{
public:
	WorldDataGenerator(BlockDataManager& _blockData);

	bool GetChunkData(int ChunkCoordX,
		int ChunkCoordZ,
		std::vector<BlockId>& ChunkData)const;

private:
	const BlockDataManager& _blockData;
	bool bUseNoise{ true };

	
	FastNoiseLite _noise;


};

// TODO:-

/**
* Chunk streaming.
* Mesh generation neighbor check
* avoid repeated generation add a dirty flag system.
* Cache generated geometry.
* Async chunk loading(load n chunks per frame to reduce hitches)
* Move config to config file and refactor as needed.
* atmospheric fog,
* Phong lighting.
* Shadows
* Ambient occlusion.
* Trees generation
* Water
* different block generation(sand shore,mineral ore vain)
* mining and placing blocks. 
* :)
*/


