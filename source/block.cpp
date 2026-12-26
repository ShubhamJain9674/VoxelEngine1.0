#include "block.h"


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





constexpr size_t Index(BlockType type)
{
	return static_cast<size_t>(type);
}

BlockDataManager::BlockDataManager()
	:_textures{}
{
	_textureAtlas = std::make_unique<Texture>("assets/textures/texture_atlas.png");
	
	_shader = std::make_unique<Shader>("shaders/vertex.shader", "shaders/fragment.shader");
	
	
	if (!_textureAtlas->Load())
	{
		// handle failed state.
	}

	//TODO :- 
	// Need to flesh out Texture atlas data 
	// load it through conf file.


	// temp : filling out grass block.


	_textures[static_cast<size_t>(BlockType::GRASS)].side = 54.0f / _atlasWidth;
	_textures[static_cast<size_t>(BlockType::GRASS)].top = 72.0f / _atlasWidth;
	_textures[static_cast<size_t>(BlockType::GRASS)].bottom = 36.0f / _atlasWidth;


}


BlockDataManager::~BlockDataManager()
{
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

const BlockTextureID& BlockDataManager::GetTextureID(BlockType type)const
{

	if (type == BlockType::COUNT)
	{
		// default texture
		return _textures[0];
	}

	return _textures[Index(type)];
}

Chunk::Chunk(const BlockDataManager& BlockData)
	:blockData(BlockData)
{
	GenerateGeometry();
}

Chunk::Chunk(int x, int y, int z,
			size_t ChunkLength, size_t ChunkBreadth,
			size_t ChunkHeight,const BlockDataManager& BlockData)
	:_x(x), _y(y), _z(z),
	_chunkLength(ChunkLength),
	_chunkBreadth(ChunkBreadth),
	_chunkHeight(ChunkHeight), blockData(BlockData),
	_chunkSize(CalculateChunkSize(_chunkLength, _chunkBreadth, _chunkHeight))
{
	//_chunkSize = CalculateChunkSize(_chunkLength, _chunkBreadth, _chunkHeight);
	GenerateGeometry();
}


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

Chunk::~Chunk()
{
	GLCall(glDeleteVertexArrays(1, &_VAO));
	GLCall(glDeleteBuffers(1, &_IBO));
	GLCall(glDeleteBuffers(1, &_VBO));
}


void Chunk::Draw()
{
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
	GLCall(glUseProgram(0));
}


inline void Chunk::GetCoordFromPos(int block,int& x,int& y,int& z)
{
	z = block / (_chunkLength * _chunkBreadth);
	y = (block % (_chunkLength * _chunkBreadth)) / _chunkLength;
	x = block % _chunkLength;
}

inline int Chunk::GetPosFromCoord(int x, int y, int z)
{
	return (z * _chunkLength * _chunkBreadth) + (y * _chunkLength) + x;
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

	if (x >= _chunkLength || y >= _chunkBreadth || z >= _chunkHeight)
	{
		return true; //chunk upper boundary.
	}
	
	int index = GetPosFromCoord(x, y, z);
	return _chunkData[index] == BlockType::AIR;
}


void Chunk::AddExposedFaceData(int x, int y, int z)
{
	if (IsAir(x-1,y,z))
	{
		AddLeftFaceData(x, y, z);
	}
	

	if (IsAir(x + 1, y, z))
	{
		AddRightFaceData(x, y, z);
	}

	if (IsAir(x, y - 1, z))
	{
		AddBackFaceData(x, y, z);
	}

	if (IsAir(x, y + 1, z))
	{
		AddFrontFaceData(x, y, z);
	}

	if (IsAir(x, y, z - 1))
	{
		AddBottomFaceData(x, y, z);
	}
	if (IsAir(x, y + 1, z + 1))
	{
		AddTopFaceData(x, y, z);
	}
}




void Chunk::AddFrontFaceData(int x, int y, int z)
{


	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);
	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockType type = _chunkData[GetPosFromCoord(x, y, z)];

	float U_LOWER;
	float U_UPPER;
	float V_LOWER;
	float V_UPPER;

	GetSideUV(type, U_LOWER, U_UPPER, V_LOWER, V_UPPER);

	_vertices.insert(_vertices.end(), {
			X    , Y, Z    , U_LOWER, V_LOWER,
			X + 1, Y, Z    , U_UPPER, V_LOWER,
			X + 1, Y, Z + 1, U_UPPER, V_UPPER,
			X    , Y, Z + 1, U_LOWER, V_UPPER
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 3,
			index + 3,index + 2,index + 1
		});


}

void Chunk::AddBackFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockType type = _chunkData[GetPosFromCoord(x, y, z)];

	float U_LOWER;
	float U_UPPER;
	float V_LOWER;
	float V_UPPER;

	GetSideUV(type, U_LOWER, U_UPPER, V_LOWER, V_UPPER);

	_vertices.insert(_vertices.end(), {
			X    , Y - 1, Z    , U_LOWER, V_LOWER,
			X + 1, Y - 1, Z    , U_UPPER, V_LOWER,
			X + 1, Y - 1, Z + 1, U_UPPER, V_UPPER,
			X    , Y - 1, Z + 1, U_LOWER, V_UPPER
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 3,
			index + 3,index + 2,index + 1
		});

}

void Chunk::AddLeftFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockType type = _chunkData[GetPosFromCoord(x, y, z)];

	float U_LOWER;
	float U_UPPER;
	float V_LOWER;
	float V_UPPER;

	GetSideUV(type, U_LOWER, U_UPPER, V_LOWER, V_UPPER);

	_vertices.insert(_vertices.end(), {
		X , Y - 1, Z    , U_LOWER, V_LOWER,			
		X , Y    , Z    , U_UPPER, V_LOWER,
		X , Y    , Z + 1, U_UPPER, V_UPPER,
		X , Y - 1, Z + 1, U_LOWER, V_UPPER
	});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 3,
			index + 3,index + 2,index + 1
	});
}

void Chunk::AddRightFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockType type = _chunkData[GetPosFromCoord(x, y, z)];

	float U_LOWER;
	float U_UPPER;
	float V_LOWER;
	float V_UPPER;

	GetSideUV(type, U_LOWER, U_UPPER, V_LOWER, V_UPPER);

	_vertices.insert(_vertices.end(), {
		X , Y - 1, Z    , U_LOWER, V_LOWER,
		X , Y    , Z    , U_UPPER, V_LOWER,
		X , Y    , Z + 1, U_UPPER, V_UPPER,
		X , Y - 1, Z + 1, U_LOWER, V_UPPER
		});


	_vertices.insert(_vertices.end(), {
		X + 1, Y - 1, Z    , 0.0f, 0.0f,
		X + 1, Y    , Z    , 1.0f, 0.0f,
		X + 1, Y    , Z + 1, 1.0f, 1.0f,
		X + 1, Y - 1, Z + 1, 0.0f, 1.0f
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

	BlockType type = _chunkData[GetPosFromCoord(x, y, z)];

	float U_LOWER;
	float U_UPPER;
	float V_LOWER;
	float V_UPPER;

	GetTopUV(type, U_LOWER, U_UPPER, V_LOWER, V_UPPER);

	_vertices.insert(_vertices.end(), {
		X    , Y    , Z + 1, U_LOWER, V_LOWER,
		X + 1, Y    , Z + 1, U_LOWER, V_LOWER,
		X + 1, Y - 1, Z + 1, V_UPPER, V_UPPER,
		X    , Y - 1, Z + 1, V_LOWER, V_UPPER
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 3,
			index + 3,index + 2,index + 1
		});

}

void Chunk::AddBottomFaceData(int x, int y, int z)
{
	uint32_t index = static_cast<uint32_t>(_vertices.size() / 5);

	float X = static_cast<float>(x);
	float Y = static_cast<float>(y);
	float Z = static_cast<float>(z);

	BlockType type = _chunkData[GetPosFromCoord(x, y, z)];
	float U_LOWER;
	float U_UPPER;
	float V_LOWER;
	float V_UPPER;

	GetBottomUV(type, U_LOWER, U_UPPER, V_LOWER, V_UPPER);

	_vertices.insert(_vertices.end(), {
		X    , Y    , Z , U_LOWER, V_LOWER,
		X + 1, Y    , Z , U_LOWER, V_LOWER,
		X + 1, Y - 1, Z , U_UPPER, V_UPPER,
		X    , Y - 1, Z , U_LOWER, V_UPPER
		});

	_indices.insert(_indices.end(), {
			index    ,index + 1,index + 3,
			index + 3,index + 2,index + 1
		});
}

void Chunk::GetSideUV(BlockType type,float& u_lower,
					  float& u_upper,
	                  float& v_lower,
					  float& v_upper)
{
	// Refactor after DS changes.
	BlockTextureID textureData = blockData.GetTextureID(type);

	u_lower = textureData.side;
	u_upper = textureData.side + ((blockData.GetAtlasWidth()) / blockData.GetTextureSize());
	v_lower = 0;
	v_upper = blockData.GetAtlasHeight() / blockData.GetTextureSize();
	//......
}

void Chunk::GetTopUV(BlockType type, float& u_lower, float& u_upper, float& v_lower, float& v_upper)
{
	// Refactor after DS changes.
	BlockTextureID textureData = blockData.GetTextureID(type);

	u_lower = textureData.top;
	u_upper = textureData.top + ((blockData.GetAtlasWidth()) / blockData.GetTextureSize());
	v_lower = 0;
	v_upper = blockData.GetAtlasHeight() / blockData.GetTextureSize();
	//......
}

void Chunk::GetBottomUV(BlockType type,float& u_lower, float& u_upper, float& v_lower, float& v_upper)
{
	// Refactor after DS changes.
	BlockTextureID textureData = blockData.GetTextureID(type);

	u_lower = textureData.bottom;
	u_upper = textureData.bottom + ((blockData.GetAtlasWidth()) / blockData.GetTextureSize());
	v_lower = 0;
	v_upper = blockData.GetAtlasHeight() / blockData.GetTextureSize();
	//......

}

/*
* From the block data in the chunk.
* It calculates what all faces are exposed (no neighbor).
* Generates a geometry of required points.
* Fills up the vertices and indices array.
*/
void Chunk::GenerateGeometry()
{
	for (int z = 0; z < _chunkHeight; z++)
	{
		for (int y = 0; y < _chunkBreadth; y++)
		{
			for (int x = 0;x < _chunkLength; x++)
			{
				//int index = GetPosFromCoord(x,y,z);
				AddExposedFaceData(x,y,z);
			}
		}
	}

}





