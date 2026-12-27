#include "block.h"
#include "filehandling.h"
#include <cassert>

Voxel::Voxel()
{

}


bool Voxel::Init()
{
	GLCall(glGenVertexArrays(1, &_VAO));
	GLCall(glBindVertexArray(_VAO));

	GLCall(glGenBuffers(1, &_IBO));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _IBO));

	GLCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER,
		sizeof(_indices),
		_indices,
		GL_STATIC_DRAW
	));

	GLCall(glGenBuffers(1, &_VBO));
	GLCall(glBindBuffer(GL_ARRAY_BUFFER, _VBO));
	GLCall(glBufferData(GL_ARRAY_BUFFER,
		sizeof(_vertices),
		_vertices,
		GL_STATIC_DRAW
	));

	GLCall(glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(_vertices[0]) * 5,
		0
	));
	GLCall(glEnableVertexAttribArray(0));

	GLCall(glVertexAttribPointer(
		1,
		2,
		GL_FLOAT,
		GL_FALSE,
		sizeof(_vertices[0]) * 5,
		(void*)(3 * sizeof(_vertices[0]))
	));

	GLCall(glEnableVertexAttribArray(1));

	GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
	GLCall(glBindVertexArray(0));

	
	return true;
}


Voxel::~Voxel()
{
	GLCall(glDeleteVertexArrays(1, &_VAO));
	GLCall (glDeleteBuffers(1, &_IBO));
	GLCall(glDeleteBuffers(1, &_VBO));
}


void Voxel::DrawVoxel()
{

	GLCall(glBindVertexArray(_VAO));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,_IBO));
	GLCall(glDrawElements(GL_TRIANGLES,36, GL_UNSIGNED_INT, 0));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
	GLCall(glBindVertexArray(0));

	GLCall(glUseProgram(0));
}







BlockDataManager::BlockDataManager()
{

	// Load Texture atlas.
	_textureAtlas = std::make_unique<Texture>("assets/textures/texture_atlas.png");
	
	// Make Shader.
	_shader = std::make_unique<Shader>("shaders/vertex.shader", "shaders/fragment.shader");
	
	
	if (!_textureAtlas->Load())
	{
		// handle failed state.
	}

	FileManager::LoadBlocksData(_blocks);
	FileManager::LoadTextureData(_textureDataMap,_atlasWidth,_atlasHeight);
	FileManager::LoadBlockTextureMappingData(_textureIdMap,_blocks);


}


BlockDataManager::~BlockDataManager()
{
}


/*Returns Texture Id for the particular blockId*/
const BlockTextureID& BlockDataManager::GetTextureID(BlockId id) const
{
	if (_textureIdMap.find(id) != _textureIdMap.end())
	{
		return _textureIdMap.at(id);
	}

	return BlockTextureID();
}

BlockId BlockDataManager::GetDefaultBlockID()const
{
	if (_blocks.find("GRASS") == _blocks.end())
	{
		return 0;
	}
	return _blocks.at("GRASS");
}


TextureUVBound BlockDataManager::GetTextureUVBound(TextureId textureId)const
{
	if (_textureDataMap.find(textureId) == _textureDataMap.end())
	{
		std::cout << "Warning : Wrong texture ID passed to GetTextureUVBound : " << textureId << std::endl;
		return TextureUVBound();
	}

	const BlockTextureData& data = _textureDataMap.at(textureId);
	TextureUVBound bound;

	bound.lower_u = data.coordx / _atlasWidth;
	bound.lower_v = data.coordy / _atlasWidth;

	bound.upper_u = bound.lower_u + data.width / _atlasWidth;
	bound.upper_v = bound.lower_v + data.height / _atlasHeight;

	return bound;
}

//Deprecated
/*
void BlockDataManager::DrawBlock(RenderData& renderData,BlockType type, glm::vec3 pos)
{
	renderData.model = glm::translate(
		renderData.model,
		pos
	);

	_shader->UseShader();

	auto& texture = GetTextures(type);
	texture.side->Use();

	_shader->UpdateUniformData(renderData);

	if (_voxel)
	{
		_voxel->DrawVoxel();
	}
}
*/


//Chunk::Chunk(BlockDataManager& BlockData)
//	:blockData(BlockData)
//{
//	//GenerateGeometry(); [deprecated] To be explicitly called.
//}

Chunk::Chunk(int x, int y, int z,BlockDataManager& BlockData)
	:_x(x), _y(y), _z(z),blockData(BlockData)
{
	_chunkData = std::vector<BlockId>(ChunkManager::CHUNK_SIZE, blockData.GetDefaultBlockID());
}

/*
* [Deprecated]
void Chunk::Init()
{
	GLCall(glGenVertexArrays(1, &_VAO));
	GLCall(glBindVertexArray(_VAO));

	GLCall(glGenBuffers(1, &_IBO));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _IBO));

	GLCall(glBufferData(
		GL_ELEMENT_ARRAY_BUFFER,
		_indices.size() * sizeof(_indices[0]),
		_indices.data(),
		GL_STATIC_DRAW
	));

	GLCall(glGenBuffers(1, &_VBO));
	GLCall(glBindBuffer(GL_ARRAY_BUFFER, _VBO));
	GLCall(glBufferData(
		GL_ARRAY_BUFFER,
		_vertices.size() * sizeof(_vertices[0]),
		_vertices.data(),
		GL_STATIC_DRAW
	));

	GLCall(glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(_vertices[0]) * 5,
		0
	));

	GLCall(glEnableVertexAttribArray(0));


	GLCall(glVertexAttribPointer(
		1,
		2,
		GL_FLOAT,
		GL_FALSE,
		sizeof(_vertices[0]) * 5,
		(void*)(3 * sizeof(_vertices[0]))
	));


	GLCall(glEnableVertexAttribArray(1));

	GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
	GLCall(glBindVertexArray(0));


}

*/


/*
* Allocate Buffers for The chunk
* Naive Allocation method : for simplicity.
* Later can be refactored to dynamically increasing buffer on demand
*/
void Chunk::Init()
{
	GLCall(glGenVertexArrays(1, &_VAO));
	GLCall(glBindVertexArray(_VAO));

	GLCall(glGenBuffers(1, &_IBO));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _IBO));


	const size_t theoriticalMaxFaces = (6ULL * ChunkManager::CHUNK_LENGTH
							* ChunkManager::CHUNK_BREADTH 
							* ChunkManager::CHUNK_HEIGHT);

	_vertexBufferCapacity = theoriticalMaxFaces * 4 * 5 * sizeof(float);
	_indexBufferCapacity = theoriticalMaxFaces * 2 * 3 * sizeof(unsigned int);

	GLCall(glBufferData(
		GL_ELEMENT_ARRAY_BUFFER,
		_indexBufferCapacity,
		nullptr,
		GL_DYNAMIC_DRAW
	));

	GLCall(glGenBuffers(1, &_VBO));
	GLCall(glBindBuffer(GL_ARRAY_BUFFER, _VBO));
	GLCall(glBufferData(
		GL_ARRAY_BUFFER,
		_vertexBufferCapacity,
		nullptr,
		GL_DYNAMIC_DRAW
	));

	GLCall(glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		5 * sizeof(float),
		0
	));

	GLCall(glEnableVertexAttribArray(0));


	GLCall(glVertexAttribPointer(
		1,
		2,
		GL_FLOAT,
		GL_FALSE,
		sizeof(_vertices[0]) * 5,
		(void*)(3 * sizeof(_vertices[0]))
	));


	GLCall(glEnableVertexAttribArray(1));

	GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
	GLCall(glBindVertexArray(0));
}


/*
*Updates the Opengl Buffer data with the currently loaded values in vertices and indices.
* To be called after loadingData and generating geometry.
*/
void Chunk::DispatchData()
{
	assert(_vertices.size() * sizeof(float) <= _vertexBufferCapacity);
	assert(_indices.size() * sizeof(float) <= _indexBufferCapacity);

	GLCall(glBindVertexArray(_VAO));

	GLCall(glBindBuffer(GL_ARRAY_BUFFER, _VBO));

	GLCall(glBufferSubData(
		GL_ARRAY_BUFFER,
		0,
		_vertices.size() * sizeof(float),
		_vertices.data()
	));

	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _IBO));

	GLCall(glBufferSubData(
		GL_ELEMENT_ARRAY_BUFFER,
		0,
		_indices.size() * sizeof(unsigned int),
		_indices.data()
	));

	GLCall(glBindVertexArray(0));


	GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
}


/*
* Gets A different ChunkData from Generator
* x,y passed are worldCoordinates.
*/
void Chunk::UpdateData(const WorldDataGenerator& WorldData, int ChunkX, int ChunkZ)
{
	if (!WorldData.GetChunkData(ChunkX,ChunkZ,_chunkData))
	{
		std::cout << "Default Terrain Data was loaded!" << std::endl;
	}

	_x = ChunkX * ChunkManager::CHUNK_LENGTH;
	_z = ChunkZ * ChunkManager::CHUNK_BREADTH;

	_chunkX = ChunkX;
	_chunkZ = ChunkZ;
}



Chunk::~Chunk()
{
	GLCall(glDeleteVertexArrays(1, &_VAO));
	GLCall(glDeleteBuffers(1, &_IBO));
	GLCall(glDeleteBuffers(1, &_VBO));
}


void Chunk::Draw(RenderData& renderData)
{
	renderData.model = glm::translate(glm::mat4(1.0), glm::vec3(_x, _y, _z));
	blockData.UpdateUniformData(renderData);

	GLCall(glBindVertexArray(_VAO));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _IBO));
	GLCall(glDrawElements(
		GL_TRIANGLES,
		_indices.size(),
		GL_UNSIGNED_INT,
		0
	));
	GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
	GLCall(glBindVertexArray(0));

}


inline void Chunk::GetCoordFromPos(int block,int& x,int& y,int& z)
{
	z = block / (ChunkManager::CHUNK_LENGTH * ChunkManager::CHUNK_HEIGHT);
	y = (block % (ChunkManager::CHUNK_LENGTH * ChunkManager::CHUNK_HEIGHT)) / ChunkManager::CHUNK_LENGTH;
	x = block % ChunkManager::CHUNK_LENGTH;
}

inline int Chunk::GetPosFromCoord(int x, int y, int z)
{
	return (z * ChunkManager::CHUNK_LENGTH * ChunkManager::CHUNK_HEIGHT) + (y * ChunkManager::CHUNK_LENGTH) + x;
}

/*
*Helper function. quick check if its air or out of bound.
*/
inline bool Chunk::IsAir(int x, int y, int z)
{
	if (x  < 0 || y < 0 || z < 0)
	{
		return true; //chunk boundary.
	}

	if (x >= ChunkManager::CHUNK_LENGTH || y >= ChunkManager::CHUNK_HEIGHT  || z >= ChunkManager::CHUNK_BREADTH)
	{
		return true; //chunk upper boundary.
	}
	
	BlockId index = GetPosFromCoord(x, y, z);
	return _chunkData[index] == BlockDataManager::AIR;
}


void Chunk::AddExposedFaceData(int x, int y, int z)
{
	if (IsAir(x - 1,y,z))
	{
		AddLeftFaceData(x, y, z);
	}
	

	if (IsAir(x + 1, y, z))
	{
		AddRightFaceData(x, y, z);
	}

	if (IsAir(x, y, z - 1))
	{
		AddBackFaceData(x, y, z);
	}

	if (IsAir(x, y , z + 1))
	{
		AddFrontFaceData(x, y, z);
	}

	if (IsAir(x, y - 1, z))
	{
		AddBottomFaceData(x, y, z);
	}
	if (IsAir(x, y + 1, z))
	{
		AddTopFaceData(x, y, z);
	}
}








void Chunk::AddLeftFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockId BlockId = _chunkData[GetPosFromCoord(x, y, z)];
	TextureId TexId = blockData.GetTextureID(BlockId).side;
	TextureUVBound bound = blockData.GetTextureUVBound(TexId);

	
	_vertices.insert(_vertices.end(), {
		X , Y    , Z      , bound.lower_u, bound.lower_v,			
		X , Y    , Z + 1  , bound.upper_u, bound.lower_v,
		X , Y + 1, Z + 1  , bound.upper_u, bound.upper_v,
		X , Y + 1, Z      , bound.lower_u, bound.upper_v
	});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 2,
			index + 2,index + 3,index
	});
}

void Chunk::AddRightFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockId BlockId = _chunkData[GetPosFromCoord(x, y, z)];
	TextureId TexId = blockData.GetTextureID(BlockId).side;
	TextureUVBound bound = blockData.GetTextureUVBound(TexId);

	_vertices.insert(_vertices.end(), {
		X + 1, Y    , Z    , bound.lower_u, bound.lower_v,
		X + 1, Y    , Z + 1, bound.upper_u, bound.lower_v,
		X + 1, Y + 1, Z + 1, bound.upper_u, bound.upper_v,
		X + 1, Y + 1, Z    , bound.lower_u, bound.upper_v
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 2,
			index + 2,index + 3,index
		});
}
void Chunk::AddFrontFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockId BlockId = _chunkData[GetPosFromCoord(x, y, z)];
	TextureId TexId = blockData.GetTextureID(BlockId).side;
	TextureUVBound bound = blockData.GetTextureUVBound(TexId);


	_vertices.insert(_vertices.end(), {
		X    , Y    , Z + 1, bound.lower_u, bound.lower_v,
		X + 1, Y    , Z + 1, bound.upper_u, bound.lower_v,
		X + 1, Y + 1, Z + 1, bound.upper_u, bound.upper_v,
		X    , Y + 1, Z + 1, bound.lower_u, bound.upper_v
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 2,
			index + 2,index + 3,index
		});

}

void Chunk::AddBackFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockId BlockId = _chunkData[GetPosFromCoord(x, y, z)];
	TextureId TexId = blockData.GetTextureID(BlockId).side;
	TextureUVBound bound = blockData.GetTextureUVBound(TexId);

	_vertices.insert(_vertices.end(), {
		X    , Y    , Z , bound.lower_u, bound.lower_v,
		X + 1, Y    , Z , bound.upper_u, bound.lower_v,
		X + 1, Y + 1, Z , bound.upper_u, bound.upper_v,
		X    , Y + 1, Z , bound.lower_u, bound.upper_v
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 3,
			index + 3,index + 2,index + 1
		});
}

void Chunk::AddTopFaceData(int x, int y, int z)
{

	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);
	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockId BlockId = _chunkData[GetPosFromCoord(x, y, z)];

	TextureId TexId = blockData.GetTextureID(BlockId).top;

	TextureUVBound bound = blockData.GetTextureUVBound(TexId);


	_vertices.insert(_vertices.end(), {
			X    , Y + 1, Z    , bound.lower_u, bound.lower_v,
			X    , Y + 1, Z + 1, bound.upper_u, bound.lower_v,
			X + 1, Y + 1, Z + 1, bound.upper_u, bound.upper_v,
			X + 1, Y + 1, Z    , bound.lower_u, bound.upper_v
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 2,
			index + 2,index + 3,index 
		});
}



void Chunk::AddBottomFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockId BlockId = _chunkData[GetPosFromCoord(x, y, z)];
	TextureId TexId = blockData.GetTextureID(BlockId).bottom;
	TextureUVBound bound = blockData.GetTextureUVBound(TexId);


	_vertices.insert(_vertices.end(), {
			X    , Y    , Z    , bound.lower_u, bound.lower_v,
			X    , Y    , Z + 1, bound.upper_u, bound.lower_v,
			X + 1, Y    , Z + 1, bound.upper_u, bound.upper_v,
			X + 1, Y    , Z    , bound.lower_u, bound.upper_v
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 2,
			index + 2,index + 3,index
		});

}





/*
* From the block data in the chunk.
* It calculates what all faces are exposed (no neighbor).
* Generates a geometry of required points.
* Fills up the vertices and indices array.
*/
void Chunk::GenerateGeometry()
{
	_vertices.clear();
	_indices.clear();

	for (int z = 0; z < ChunkManager::CHUNK_BREADTH; z++)
	{
		for (int y = 0; y < ChunkManager::CHUNK_HEIGHT; y++)
		{
			for (int x = 0;x < ChunkManager::CHUNK_LENGTH; x++)
			{
				//int index = GetPosFromCoord(x,y,z);
				if(!IsAir(x,y,z))
					AddExposedFaceData(x,y,z);
			}
		}
	}

}




ChunkManager::ChunkManager(BlockDataManager& BlockData,
						   const WorldDataGenerator& WorldData,
						   const Camera& Player)
	:_blockData(BlockData),_worldData(WorldData),_player(Player)
{

	_totalChunkCount = (2 * _renderDistanceInChunks - 1) * (2 * _renderDistanceInChunks - 1);

	_chunkStateList.resize(_totalChunkCount,ChunkState::InActive);

	for (size_t i = 0; i < _totalChunkCount; ++i)
	{
		_chunkList.push_back(std::make_unique<Chunk>(0,0,0,
													BlockData));

		_chunkList[i]->Init();
		_chunkStateList[i] = ChunkState::InActive;
	}

	for (int x = -_renderDistanceInChunks + 1; x < _renderDistanceInChunks; x++)
	{
		for (int z = -_renderDistanceInChunks + 1; z < _renderDistanceInChunks; z++)
		{
			LoadChunk(x, z);
		}
	}
}

void ChunkManager::LoadChunk(int X, int Z)
{
	// Get a chunk from free chunk list
	ChunkId id = GetInActiveChunk();
	if (id == INVALID_ID)
	{
		std::cout << "LoadingChunkFailed! : No inactive chunk" << std::endl;
		return;
	}
	
	// ask world data generator for chunk data using chunk coord.
	// get data and load data .
	_chunkList[id]->UpdateData(_worldData, X, Z);

	// generate geometry.
	_chunkList[id]->GenerateGeometry();

	// update gpu data.
	_chunkList[id]->DispatchData();
	
	// Remove From free List .Add to active List.

	_chunkStateList[id] = ChunkState::Active;
	_activeChunkMap[glm::vec2(X, Z)] = id;

	// later refactor code to AddToLoadList.
	// Load x amount / frame.
	// setup for smooth async loading.

}

void ChunkManager::UnLoadChunk(ChunkId Id)
{

	_chunkStateList[Id] = ChunkState::Unloading;
	glm::vec2 ChunkCoord = _chunkList[Id]->GetChunkCoords();
	_activeChunkMap.erase(ChunkCoord);
	_chunkStateList[Id] = ChunkState::InActive;
}

ChunkManager::ChunkId ChunkManager::GetInActiveChunk()
{
	for (int id = 0; id < _chunkStateList.size(); id++)
	{
		if (_chunkStateList[id] == ChunkState::InActive)
			return id;
	}

	return INVALID_ID;
}

void ChunkManager::Draw(RenderData& renderData)
{
	for (int id = 0; id < _chunkStateList.size(); id++)
	{
		if (_chunkStateList[id] == ChunkState::Active)
		{
			_chunkList[id]->Draw(renderData);
		}
	}
}


void ChunkManager::Update(double DeltaTime)
{
	// Get player location
	glm::vec3 playerPos = _player.GetCameraPosition();
	glm::ivec2 playerChunkCoord = glm::ivec2(glm::floor(playerPos.x / CHUNK_LENGTH),
		                                   glm::floor(playerPos.z / CHUNK_BREADTH));
	std::vector<ChunkId> UnloadList;

	for(const auto& [coord,id] : _activeChunkMap)
	{ 
		// y represent z axis.glm data struct glm::vec2 has def y which is used as z.
		bool condToDeload = (coord.x < (playerChunkCoord.x - _renderDistanceInChunks + 1)) ||
							(coord.x > (playerChunkCoord.x + _renderDistanceInChunks - 1)) ||
							(coord.y < (playerChunkCoord.y - _renderDistanceInChunks + 1)) ||
							(coord.y > (playerChunkCoord.y + _renderDistanceInChunks - 1));
		
		if (condToDeload)
		{
			UnloadList.push_back(id);
		}
	}
	// load new chunks

	for (auto id : UnloadList)
	{
		UnLoadChunk(id);
	}


	for (int x = playerChunkCoord.x - _renderDistanceInChunks + 1;
		x < playerChunkCoord.x + _renderDistanceInChunks; x++)
	{
		for (int z = playerChunkCoord.y - _renderDistanceInChunks + 1;
			z < playerChunkCoord.y + _renderDistanceInChunks; z++)
		{
			if (_activeChunkMap.find({ x,z }) == _activeChunkMap.end())
			{
				// not in list.
				LoadChunk(x,z);
			}
		}
	}

}


// TODO:- 
WorldDataGenerator::WorldDataGenerator(BlockDataManager& BlockData)
	:_blockData(BlockData)
{

	_noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
}


// TODO:-
//1. Basic Perlin noise : Generate hills and valleys.
//2. Multiple octaves : Add natural terrain detail.
//3. Chunk continuity : Ensure adjacent chunks share exactly matching border heights.
//4. Normals : Calculate smooth lighting across terrain.


bool WorldDataGenerator::GetChunkData(
						int ChunkCoordX,
						int ChunkCoordZ,
						std::vector<BlockId>& ChunkData)const
{
	// temp:-
	if (!bUseNoise)
	{
		ChunkData = std::vector<BlockId>(ChunkManager::CHUNK_SIZE, _blockData.GetDefaultBlockID());
		return false;
	}

	// height generation.

	ChunkData = std::vector<BlockId>(ChunkManager::CHUNK_SIZE, 4);



	
	for (int blockx = 0; blockx < ChunkManager::CHUNK_LENGTH; blockx++)
	{
		for (int blockz = 0; blockz < ChunkManager::CHUNK_BREADTH; blockz++)
		{
			for (int blocky = DEFAULT_STONE_LEVEL; blocky < DEFAULT_TERRAIN_HEIGHT_LIMIT; blocky++)
			{

				int index = (blockz * ChunkManager::CHUNK_LENGTH
					* ChunkManager::CHUNK_HEIGHT)
					+ (blocky * ChunkManager::CHUNK_LENGTH) + blockx;

				ChunkData[index] = 2;
			}
		}
	}


	//removing blocks
	for (int blockx = 0; blockx < ChunkManager::CHUNK_LENGTH; blockx++)
	{
		for (int blockz = 0; blockz < ChunkManager::CHUNK_BREADTH; blockz++)
		{
			int WorldX = blockx + ChunkCoordX * ChunkManager::CHUNK_LENGTH;
			int WorldZ = blockz + ChunkCoordZ * ChunkManager::CHUNK_BREADTH;

			float NoiseValue = _noise.GetNoise(float(WorldX), float(WorldZ));
			float GeneratedHeight = (NoiseValue + 1.0f) * 0.5f;

			assert(DEFAULT_SEA_LEVEL <= DEFAULT_TERRAIN_HEIGHT_LIMIT);
			assert(DEFAULT_TERRAIN_HEIGHT_LIMIT <= DEFAULT_CHUNK_HEIGHT);


			GeneratedHeight = (GeneratedHeight * (DEFAULT_TERRAIN_HEIGHT_LIMIT - DEFAULT_SEA_LEVEL))
							+ DEFAULT_SEA_LEVEL;

			for (int blocky = static_cast<int>(GeneratedHeight); blocky < ChunkManager::CHUNK_HEIGHT; blocky++)
			{

				int index = (blockz * ChunkManager::CHUNK_LENGTH 
							* ChunkManager::CHUNK_HEIGHT) 
							+ (blocky * ChunkManager::CHUNK_LENGTH) + blockx;

				ChunkData[index] = BlockDataManager::AIR ;
			}
		}
	}



	return true;
}



