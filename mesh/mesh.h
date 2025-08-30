#pragma once

////////////////////////////////////////////////////////////////////////////////////
//	This source file is part of v71's engine
//
//	Copyright (c) 2011-2016 v71 
//
//	Permission is hereby granted, free of charge, to any person obtaining a copy
//	of this software and associated documentation files (the "Software"), to deal
//	in the Software without restriction, including without limitation the rights
//	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//	copies of the Software, and to permit persons to whom the Software is
//	furnished to do so, subject to the following conditions:
//
//	The above copyright notice and this permission notice shall be included in
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

//////////////////////////////////////////////////////////////////////////////
// TO DO :

namespace vml
{
	namespace meshes
	{

		//////////////////////////////////////////////////////////////////
		// POD vertex struct  this layout maps directly to the shaders
		// don't try to change order!
		
		typedef	struct AlignedVertexDataStruct
		{
				GLfloat Pos[4];				// homogeneous point coordinates									 
				GLfloat Normal[3];			// normal coordinates												 
				GLfloat UV[2];				// texture coordinates												 
				GLfloat Color[4];			// color coordiantes ( rgba )										 
				GLubyte Padding[12];		// Pads the struct out to 64 bytes for performance increase
		
		} Vertex3d;

		/////////////////////////////////////////////////////////////////
		// mesh class
	
		class Mesh3d : public vml::Asset
		{
			
			private:

				unsigned int					Surfaces;			// Triangles for this mesh
				unsigned int					Vertices;			// Vertices for this mesh
				unsigned int					Indices;			// vbo indices for surfaces
				float							Radius;				// radius
				glm::vec3						BoundingBoxMin;		// bounding box minimum
				glm::vec3						BoundingBoxMax;		// bounding box maximum
				glm::vec3						BoundingBoxExtents; // bounding box dimensions
				GLuint							VAOid;				// vertex array object id
				GLuint							VertexBufferObject; // vertex buffer object
				GLuint							IndexBufferObject;	// surface index buffer object

				// ---------------------------------------------------------------
				// Memory clearing :
				// Resets all data to initial values (0) and 
				// clears vertex, surface and surface indices arrays
				// releases also vao(s).

				void ReleaseAll()
				{
					// sets data members to initial values

					Surfaces           = 0;
					Vertices           = 0;
					Indices            = 0;
					Radius             = 0;
					BoundingBoxMin     = glm::vec3(0, 0, 0);
					BoundingBoxMax     = glm::vec3(0, 0, 0);
					BoundingBoxExtents = glm::vec3(0, 0, 0);

					// delete vbo

					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
				}

				// ---------------------------------------------------------------
				// vbo creation

				void CreateVBO(const std::vector<Vertex3d> &VertexArray, const std::vector<unsigned int> &SurfaceIndices)
				{
					// Create the vertex array object for the mesh.
					//
					// The buffer objects that are to be used by the vertex stage of the GL
					// are collected together to form a vertex array object. All state related
					// to the definition of data used by the vertex processor is encapsulated
					// in a vertex array object.
					//
					// Vertex array objects maintain state. Any required vertex and index
					// buffer objects are created and bound to the vertex array object. Then
					// any vertex shader generic shader input variables are mapped to the
					// vertex data stored in the vertex buffer objects bound to the vertex
					// array object. All of this only needs to be done once when using vertex
					// array objects.

					// Clear VAO

					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }

					// Create the VAO

					// Map the generic vertex attributes used by the mesh's shader program to
					// the mesh's vertex data stored in the vertex buffer object.

					GLuint AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
					GLuint AttributeNormal   = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
					GLuint AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
					GLuint AttributeColor    = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

					glGenVertexArrays(1, &VAOid);
					glBindVertexArray(VAOid);

					// Create the Vertex Buffer Object 

					glGenBuffers(1, &VertexBufferObject);
					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
					glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

					// Create the Index Buffer Object 

					glGenBuffers(1, &IndexBufferObject);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
					glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices * sizeof(unsigned int), &SurfaceIndices[0], GL_STATIC_DRAW);

					// specify vertex attributes

					glEnableVertexAttribArray(AttributePosition);
					glEnableVertexAttribArray(AttributeNormal);
					glEnableVertexAttribArray(AttributeTexCoord);
					glEnableVertexAttribArray(AttributeColor);

					glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
					glVertexAttribPointer(AttributeNormal,   3, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
					glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
					glVertexAttribPointer(AttributeColor,    4, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

					// unbinds buffers

					glBindVertexArray(0);
					glBindBuffer(GL_ARRAY_BUFFER, 0);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

				}

		public:

				// ---------------------------------------------------------------
				//	query functions 

				// get mesh Vertex array size

				unsigned int	  GetVertexCount()		   const { return Vertices; }				// get mesh Vertex array size
				float			  GetRadius()			   const { return Radius; }					// get mesh bounding sphere radius
				unsigned int	  GetIndicesCount()		   const { return Indices; }				// get mesh indices array
				unsigned int	  GetSurfaceCount()		   const { return Surfaces; }				// gets number of surfaces
				float			  GetWidth()			   const { return BoundingBoxExtents[0]; }	// get mesh bounding box width
				float			  GetHeight()			   const { return BoundingBoxExtents[1]; }	// get mesh bounding box height
				float			  GetDepth()			   const { return BoundingBoxExtents[2]; }	// get mesh bounding box depth
				GLuint			  GetVAOId()			   const { return VAOid; }					// get mesh vao id
				GLuint			  GetVBOId()			   const { return VertexBufferObject; }		// get vbo id
				GLuint			  GetIBOId()			   const { return IndexBufferObject; }		// get ibo id
				const glm::vec3   &GetBoundingBoxMin()	   const { return BoundingBoxMin; }			// get mesh minimum bounding box
				const glm::vec3   &GetBoundingBoxMax()	   const { return BoundingBoxMax; }			// get mesh maximum bounding box
				const glm::vec3   &GetBoundingBoxExtents() const { return BoundingBoxExtents; }		// get mesh bounding box extents

				// ---------------------------------------------------------------
				// load mesh , path is embedded into filename ,no args needed
			
				bool Load(const std::string &resourcefilename, void *args)
				{
					// validate extension

					std::string ext = vml::strings::SplitPath::GetExtension(ResourceFileName).c_str();

					if (ext != "3df")
						vml::os::Error("Mesh3d : Wrong extension ' %s '", ResourceFileName.c_str());

//					vml::os::Trace(L"%s\n",vml::strings::StringConverter::FromStringToWString(ResourceFileName).c_str());

					FILE *stream;

					// models are loaded according to the model's path

					errno_t err = fopen_s(&stream, ResourceFileName.c_str(), "rb");

					if (err == 0)
					{
						unsigned int flags;
						unsigned int vertices;
						unsigned int surfaces;
						unsigned int indices;
						float radius;
						float Min[4];
						float Max[4];
						std::vector<Vertex3d> vertexarray;
						std::vector<unsigned int> surfaceindices;

						ReleaseAll();

						// read number of vertices

						fread(&vertices, sizeof(unsigned int), 1, stream);

						for (size_t i = 0; i < vertices; i++)
						{

							float p[4];
							float n[3];
							float c[4];
							float t[2];

							fread(&p, sizeof(float), 4, stream);
							fread(&n, sizeof(float), 3, stream);
							fread(&t, sizeof(float), 2, stream);
							fread(&c, sizeof(float), 4, stream);

						//	vml::os::Trace("%d v( %f %f %f %f ) , n( %f %f %f ) , t ( %f %f ) , c( %f %f %f %f )\n",i,
						//					   p[0] , p[1]  , p[2] , p[3],
						//					   n[0] , n[1]  , n[2] ,
						//					   t[0] , t[1] ,
						//					   c[0] , c[1]  , c[2] , c[3] );

							Vertex3d NewVertex;

							// store vertex position

							NewVertex.Pos[0] = p[0];
							NewVertex.Pos[1] = p[1];
							NewVertex.Pos[2] = p[2];
							NewVertex.Pos[3] = 1.0f;

							// store normal

							NewVertex.Normal[0] = n[0];
							NewVertex.Normal[1] = n[1];
							NewVertex.Normal[2] = n[2];

							// store uv coordinates

							NewVertex.UV[0] = t[0];
							NewVertex.UV[1] = t[1];

							// store color 

							NewVertex.Color[0] = c[0];
							NewVertex.Color[1] = c[1];
							NewVertex.Color[2] = c[2];
							NewVertex.Color[3] = c[3];

							// Pads the struct out to 64 bytes for performance increase

							NewVertex.Padding[ 0] = 0;
							NewVertex.Padding[ 1] = 0;
							NewVertex.Padding[ 2] = 0;
							NewVertex.Padding[ 3] = 0;
							NewVertex.Padding[ 4] = 0;
							NewVertex.Padding[ 5] = 0;
							NewVertex.Padding[ 6] = 0;
							NewVertex.Padding[ 7] = 0;
							NewVertex.Padding[ 8] = 0;
							NewVertex.Padding[ 9] = 0;
							NewVertex.Padding[10] = 0;
							NewVertex.Padding[11] = 0;

							// push new vertex structure into vertex array

							vertexarray.emplace_back(NewVertex);

							// increase vertex counter

							Vertices++;

						}

						// read surfaces
						// actually this code skips surfaces definitions,
						// becasue we do not need to store surface informations
						// since the data is uploaded into the gpu

						fread(&surfaces, sizeof(unsigned int), 1, stream);

						// read surfaces

						for (size_t i = 0; i < surfaces; i++)
						{
							unsigned int p1, p2, p3;

							fread(&p1, sizeof(unsigned int), 1, stream);
							fread(&p2, sizeof(unsigned int), 1, stream);
							fread(&p3, sizeof(unsigned int), 1, stream);
							fread(&flags, sizeof(unsigned int), 1, stream);
						}

						Surfaces = surfaces;

						// read surface indices for vbo indexing

						fread(&indices, sizeof(unsigned int), 1, stream);

						Indices = indices;

						// read surfaces

						surfaceindices.resize(indices);

						fread(&surfaceindices[0], sizeof(unsigned int), indices, stream);

						// read metrics

						fread(&Min, sizeof(float), 3, stream);
						fread(&Max, sizeof(float), 3, stream);
						fread(&radius, sizeof(float), 1, stream);

						//read mesh flags

						fread(&flags, sizeof(unsigned int), 1, stream);

						// fill metrics data

						BoundingBoxMin = glm::vec3(Min[0], Min[1], Min[2]);
						BoundingBoxMax = glm::vec3(Max[0], Max[1], Max[2]);

						// compute simple metrics for this mesh

						BoundingBoxExtents = BoundingBoxMax - BoundingBoxMin;
						Radius = radius;

						// create vbos

						CreateVBO(vertexarray, surfaceindices);

						// close stream

						if (fclose(stream) != 0)
							vml::os::Error("Mesh3d : Cannot close %s", ResourceFileName.c_str());

						return true;
					}
					else
					{
						vml::os::Error("Mesh3d : Cannot load mesh ' %s ' ( error code : %d )", ResourceFileName.c_str(), err);
					}

					return false;
				}

				// ---------------------------------------------------------------
				// dumps mesh flags
			
				const std::string Dump()
				{
					// dump mesh

					std::string text = vml::strings::StringFormat::Text("FileName : {0}\n", ResourceFileName.c_str());

					text += vml::strings::StringFormat::Text("Vertices : {0}\n", Vertices);
					text += vml::strings::StringFormat::Text("Surfaces : {0}\n", Surfaces);
					text += vml::strings::StringFormat::Text("Indices  : {0}\n", Indices);
					text += vml::strings::StringFormat::Text("Bounding box minimum : {0} , {1} , {2}\n", BoundingBoxMin[0], BoundingBoxMin[1], BoundingBoxMin[2]);
					text += vml::strings::StringFormat::Text("Bounding box maximum : {0} , {1} , {2}\n", BoundingBoxMax[0], BoundingBoxMax[1], BoundingBoxMax[2]);
					text += vml::strings::StringFormat::Text("Bounding box extents : {0} , {1} , {2}\n", BoundingBoxExtents[0], BoundingBoxExtents[1], BoundingBoxExtents[2]);
					text += vml::strings::StringFormat::Text("Radius : {0}\n", Radius);
					text += vml::strings::StringFormat::Text("Instances : {0}\n", GetInstancesCount());

					return text;
				}

				// ---------------------------------------------------------------
				// constructors / destructors

				Mesh3d(const std::string &resourcefilename, void *args) : vml::Asset(resourcefilename, "Mesh",args)
				{
					Surfaces           = 0;
					Vertices           = 0;
					Indices            = 0;
					Radius             = 0;
					BoundingBoxMin     = glm::vec3(0, 0, 0);
					BoundingBoxMax     = glm::vec3(0, 0, 0);
					BoundingBoxExtents = glm::vec3(0, 0, 0);
					VAOid              = 0;
					VertexBufferObject = 0;
					IndexBufferObject  = 0;

					// cleans everything and uses raii paradigm to load mesh resource

					Load(resourcefilename, args);
				}

				// destructor

				~Mesh3d()
				{
					ReleaseAll();
					Log.Out("Mesh3d", "Releasing instance of Mesh3d", ResourceFileName.c_str());
				}

		};	
			
	} // end of meshes namespace

} // end of vml namespace

