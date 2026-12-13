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

	void DrawBlock(RenderData& renderData,BlockType type, glm::vec3 pos);

	const BlockTexture& GetTextures(BlockType type);

private:
	BlockTexture _textures[static_cast<size_t>(BlockType::COUNT)];


	std::unique_ptr<Voxel> _voxel{ nullptr };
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


enum BlockFace : uint8_t
{
	BACK    = 1 << 0,
	FRONT = 1 << 1,
	LEFT   = 1 << 2,
	RIGHT  = 1 << 3,
	TOP     = 1 << 4,
	BOTTOM   = 1 << 5
};

struct ExposedBlock 
{
	size_t  pos;
	uint8_t exposedFaces{0};
};

#define DEFAULT_CHUNK_LENGTH 16   //x
#define DEFAULT_CHUNK_BREADTH 16  //y
#define DEFAULT_CHUNK_HEIGHT 16   //z

#define CALC_CHUNK_SIZE(X,Y,Z) X * Y * Z 
#define DEFAULT_CHUNK_SIZE CALC_CHUNK_SIZE(DEFAULT_CHUNK_LENGTH,DEFAULT_CHUNK_BREADTH,DEFAULT_CHUNK_HEIGHT)

class Chunk
{

public:
	void GenerateGeometry();

	Chunk() {}
	Chunk(int x,int y,int z,size_t ChunkLength, size_t ChunkBreadth, size_t ChunkHeight);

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

	size_t _chunkSize{ DEFAULT_CHUNK_SIZE };
	size_t _chunkLength{ DEFAULT_CHUNK_LENGTH };
	size_t _chunkBreadth{ DEFAULT_CHUNK_BREADTH };
	size_t _chunkHeight{ DEFAULT_CHUNK_HEIGHT };
	

	int x{ 0 };
	int y{ 0 };
	int z{ 0 };

	
	//TODO : Think about how data is handled.
	// you dont need all the vertices and indices since visible faces will be calculated.
	// so memory footprint should be less.
	// what is the theoritical limit.
	// if not this is the limit.
	// 
	// There is also texture tiling issue of how you handle UV when you remove vertices.
	

	// no of blocks in a chunk * no of points in a block * data points( chunk coords(x,y,z),(u,v)) 	'
	// front top left is (0,0,0).		  
	// DEFAULT_CHUNK_SIZE * 8 * 6 should be the max theoritical size.
	
	
	
	
	//float _vertices[DEFAULT_CHUNK_SIZE * 8 * 5];
	std::vector<float> _vertices;

	// no of blocks in a chunk * no of faces in a block  * indices in a triangle * no of triangle in a face.
	//unsigned int _indices[DEFAULT_CHUNK_SIZE * 6 * 3 * 2];

	std::vector<unsigned int> _indices;

	std::vector<BlockType> _chunkData{ std::vector<BlockType>(_chunkSize, BlockType::AIR) };



};


