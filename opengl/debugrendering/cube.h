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
//	OUT OF OR IN CONNECTION WITH 7THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

///////////////////////////////////////////////////////////////////////////////////
// draw a wire cube for debu rendeirng purposes

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// debug rednering mesh class

			class WireCube
			{

				private:

					unsigned int						Vertices;					// Vertices for this mesh
					unsigned int						Indices;					// vbo indices for surfaces

					GLuint								AABBOXVAOid;				// vertex array object id
					GLuint								AABBOXVertexBufferObject;	// vertex buffer object
					GLuint								AABOXIndexBufferObject;		// surface index buffer object
					vml::debugrendering::Vertex3d		AABBOXVertexArray[8];		// array of vertices for axis aligned bounding box
					unsigned int						AASurfaceIndices[16];		// vbo surface indices 	

					GLuint								AOBBOXVAOid;				// vertex array object id
					GLuint								AOBBOXVertexBufferObject;	// vertex buffer object
					GLuint								AOBOXIndexBufferObject;		// surface index buffer object
					vml::debugrendering::Vertex3d		AOBBOXVertexArray[8];		// array of vertices for axis aligned bounding box
					unsigned int						AOSurfaceIndices[16];		// vbo surface indices 	

					float								BBoxScaleFactor;
					GLuint								ColorLocation;
					GLuint							    ModelViewProjectionMatrixLocation;
					GLuint								ShaderProgram;

					// ---------------------------------------------------------------
					// vertex ,normal and color adding

					vml::debugrendering::Vertex3d AddVertex( const glm::vec3 &p,
															 const glm::vec3 &n  = glm::vec3(0, 0, 0),
															 const glm::vec2 &uv = glm::vec2(0, 0),
															 const glm::vec4 &c  = glm::vec4(1, 1, 1, 1) )
					{
						vml::debugrendering::Vertex3d NewVertex;
						
						NewVertex.Pos[0]    = p.x;
						NewVertex.Pos[1]    = p.y;
						NewVertex.Pos[2]    = p.z;
						NewVertex.Pos[3]    = 1.0f;
						NewVertex.Normal[0] = n.x;
						NewVertex.Normal[1] = n.y;
						NewVertex.Normal[2] = n.z;
						NewVertex.UV[0]     = uv.x;
						NewVertex.UV[1]     = uv.y;
						NewVertex.Color[0]  = c.r;
						NewVertex.Color[1]  = c.g;
						NewVertex.Color[2]  = c.b;
						NewVertex.Color[3]  = c.w;

						return NewVertex;
					}

					// ---------------------------------------------------------------
					// create an axis aligned cube

					void CreateAACube()
					{
						// vertices

						AABBOXVertexArray[0] = AddVertex(glm::vec3(-0.5f, -0.5f, -0.5f));
						AABBOXVertexArray[1] = AddVertex(glm::vec3( 0.5f, -0.5f, -0.5f));
						AABBOXVertexArray[2] = AddVertex(glm::vec3( 0.5f,  0.5f, -0.5f));
						AABBOXVertexArray[3] = AddVertex(glm::vec3(-0.5f,  0.5f, -0.5f));
						AABBOXVertexArray[4] = AddVertex(glm::vec3(-0.5f, -0.5f,  0.5f));
						AABBOXVertexArray[5] = AddVertex(glm::vec3( 0.5f, -0.5f,  0.5f));
						AABBOXVertexArray[6] = AddVertex(glm::vec3(-0.5f,  0.5f,  0.5f));
						AABBOXVertexArray[7] = AddVertex(glm::vec3( 0.5f,  0.5f,  0.5f));

						Vertices = 8;

						// indices

						AASurfaceIndices[ 0] = 0;
						AASurfaceIndices[ 1] = 1;
						AASurfaceIndices[ 2] = 2;
						AASurfaceIndices[ 3] = 3;
						AASurfaceIndices[ 4] = 4;
						AASurfaceIndices[ 5] = 5;
						AASurfaceIndices[ 6] = 7;
						AASurfaceIndices[ 7] = 6;
						AASurfaceIndices[ 8] = 0;
						AASurfaceIndices[ 9] = 4;
						AASurfaceIndices[10] = 1;
						AASurfaceIndices[11] = 5;
						AASurfaceIndices[12] = 2;
						AASurfaceIndices[13] = 7;
						AASurfaceIndices[14] = 3;
						AASurfaceIndices[15] = 6;

						Indices = 16;

						// Create the VAO for axis aligned bounding box

						GLuint AttributePosition, AttributeNormal, AttributeTexCoord, AttributeColor;

						glGenVertexArrays(1, &AABBOXVAOid);
						glBindVertexArray(AABBOXVAOid);

						// Create the Vertex Buffer Object 

						glGenBuffers(1, &AABBOXVertexBufferObject);
						glBindBuffer(GL_ARRAY_BUFFER, AABBOXVertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &AABBOXVertexArray[0], GL_STATIC_DRAW);

						// Create the Index Buffer Object 

						glGenBuffers(1, &AABOXIndexBufferObject);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, AABOXIndexBufferObject);
						glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices * sizeof(GLuint), &AASurfaceIndices[0], GL_STATIC_DRAW);

						// Map the generic vertex attributes used by the mesh's shader program to
						// the mesh's vertex data stored in the vertex buffer object.

						AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
						AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
						AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
						AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

						glEnableVertexAttribArray(AttributePosition);
						glEnableVertexAttribArray(AttributeNormal);
						glEnableVertexAttribArray(AttributeTexCoord);
						glEnableVertexAttribArray(AttributeColor);

						glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
						glVertexAttribPointer(AttributeNormal, 3, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
						glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
						glVertexAttribPointer(AttributeColor, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

						// unbinds buffers

						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);

					}

					// ---------------------------------------------------------------
					// create an axis oriented cube

					void CreateAOCube()
					{
						
						// vertices

						AOBBOXVertexArray[0] = AddVertex(glm::vec3(-0.5f, -0.5f, -0.5f));
						AOBBOXVertexArray[1] = AddVertex(glm::vec3( 0.5f, -0.5f, -0.5f));
						AOBBOXVertexArray[2] = AddVertex(glm::vec3( 0.5f,  0.5f, -0.5f));
						AOBBOXVertexArray[3] = AddVertex(glm::vec3(-0.5f,  0.5f, -0.5f));
						AOBBOXVertexArray[4] = AddVertex(glm::vec3(-0.5f, -0.5f,  0.5f));
						AOBBOXVertexArray[5] = AddVertex(glm::vec3( 0.5f, -0.5f,  0.5f));
						AOBBOXVertexArray[6] = AddVertex(glm::vec3(-0.5f,  0.5f,  0.5f));
						AOBBOXVertexArray[7] = AddVertex(glm::vec3( 0.5f,  0.5f,  0.5f));

						Vertices = 8;

						// indices

						AOSurfaceIndices[ 0] = 0;
						AOSurfaceIndices[ 1] = 1;
						AOSurfaceIndices[ 2] = 2;
						AOSurfaceIndices[ 3] = 3;
						AOSurfaceIndices[ 4] = 4;
						AOSurfaceIndices[ 5] = 5;
						AOSurfaceIndices[ 6] = 7;
						AOSurfaceIndices[ 7] = 6;
						AOSurfaceIndices[ 8] = 0;
						AOSurfaceIndices[ 9] = 4;
						AOSurfaceIndices[10] = 1;
						AOSurfaceIndices[11] = 5;
						AOSurfaceIndices[12] = 2;
						AOSurfaceIndices[13] = 7;
						AOSurfaceIndices[14] = 3;
						AOSurfaceIndices[15] = 6;

						Indices = 16;
						
						// Create the VAO for axis aligned bounding box

						GLuint AttributePosition, AttributeNormal, AttributeTexCoord, AttributeColor;

						glGenVertexArrays(1, &AOBBOXVAOid);
						glBindVertexArray(AOBBOXVAOid);

						// Create the Vertex Buffer Object 

						glGenBuffers(1, &AOBBOXVertexBufferObject);
						glBindBuffer(GL_ARRAY_BUFFER, AOBBOXVertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &AOBBOXVertexArray[0], GL_STATIC_DRAW);

						// Create the Index Buffer Object 

						glGenBuffers(1, &AOBOXIndexBufferObject);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, AOBOXIndexBufferObject);
						glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices * sizeof(GLuint), &AOSurfaceIndices[0], GL_STATIC_DRAW);

						// Map the generic vertex attributes used by the mesh's shader program to
						// the mesh's vertex data stored in the vertex buffer object.

						AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
						AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
						AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
						AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

						glEnableVertexAttribArray(AttributePosition);
						glEnableVertexAttribArray(AttributeNormal);
						glEnableVertexAttribArray(AttributeTexCoord);
						glEnableVertexAttribArray(AttributeColor);

						glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
						glVertexAttribPointer(AttributeNormal, 3, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
						glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
						glVertexAttribPointer(AttributeColor, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

						// unbinds buffers

						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						
					}

				public:

					// ---------------------------------------------------------------
					// axis aligned bounding box drawing

					void Draw( const glm::vec3 &bmin, const glm::vec3 &bmax,
							   const glm::vec4 &col,
							   vml::views::View *view,
							   bool drawpoints = true )
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for cube rendering");

						glm::mat4 m;

						float *mptr = glm::value_ptr(m);
						
						// scale parent matrix

						mptr[ 0] = (bmax.x - bmin.x)*BBoxScaleFactor;
						mptr[ 1] = 0;
						mptr[ 2] = 0;
						mptr[ 3] = 0;
						mptr[ 4] = 0;
						mptr[ 5] = (bmax.y - bmin.y)*BBoxScaleFactor;
						mptr[ 6] = 0;
						mptr[ 7] = 0;
						mptr[ 8] = 0;
						mptr[ 9] = 0;
						mptr[10] = (bmax.z - bmin.z)*BBoxScaleFactor;
						mptr[11] = 0;
						mptr[12] = (bmax.x + bmin.x)*0.5f;
						mptr[13] = (bmax.y + bmin.y)*0.5f;
						mptr[14] = (bmax.z + bmin.z)*0.5f;
						mptr[15] = 1;

						glm::mat4 mvp = view->GetViewProjection() * m;
						
						// Use debug shader

						glUseProgram(ShaderProgram);

						glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glUniform4f(ColorLocation, col[0], col[1], col[2], col[3]);
						glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

						glDisable(GL_CULL_FACE);

						glBindVertexArray(AABBOXVAOid);
						glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, 0);
						glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, (GLvoid*)(4 * sizeof(GLuint)));
						glDrawElements(GL_LINES, 8, GL_UNSIGNED_INT, (GLvoid*)(8 * sizeof(GLuint)));
						glEnable(GL_CULL_FACE);

						if (drawpoints)
						{
							glUseProgram(ShaderProgram);
							glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
							glUniform4f(ColorLocation, col[0], col[1], col[2], col[3]);
							glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
							glDisable(GL_CULL_FACE);
							glBindVertexArray(AABBOXVAOid);
							glPointSize(5.0f);
							glDrawArrays(GL_POINTS, 0, Vertices);
							glEnable(GL_CULL_FACE);
						}

						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						
					}

					// ---------------------------------------------------------------
					// axis aligned bounding box drawing
					
					void Draw( const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3, 
							   const glm::vec3 &p4, const glm::vec3 &p5, const glm::vec3 &p6, const glm::vec3 &p7,
							   const glm::vec4 &col,
							   vml::views::View *view,
							   bool drawpoints = true )
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");

						glm::mat4 m;

						float *mptr = glm::value_ptr(m);
						
						// identity matrix
						
						mptr[ 0] = 1;
						mptr[ 1] = 0;
						mptr[ 2] = 0;
						mptr[ 3] = 0;
						mptr[ 4] = 0;
						mptr[ 5] = 1;
						mptr[ 6] = 0;
						mptr[ 7] = 0;
						mptr[ 8] = 0;
						mptr[ 9] = 0;
						mptr[10] = 1;
						mptr[11] = 0;
						mptr[12] = 0;
						mptr[13] = 0;
						mptr[14] = 0;
						mptr[15] = 1;
						
						glm::mat4 mvp = view->GetViewProjection() * m;

						// Use debug shader

						glm::vec3 center = (p0 + p1 + p2 + p3 + p4 + p5 + p6 + p7)/8.0f;
						
						glm::vec3 u0 = p0 - center;
						glm::vec3 u1 = p1 - center;
						glm::vec3 u2 = p2 - center;
						glm::vec3 u3 = p3 - center;
						glm::vec3 u4 = p4 - center;
						glm::vec3 u5 = p5 - center;
						glm::vec3 u6 = p6 - center;
						glm::vec3 u7 = p7 - center;
					
						u0 = glm::normalize(u0);
						u1 = glm::normalize(u1);
						u2 = glm::normalize(u2);
						u3 = glm::normalize(u3);
						u4 = glm::normalize(u4);
						u5 = glm::normalize(u5);
						u6 = glm::normalize(u6);
						u7 = glm::normalize(u7);

						float BBoxScaleFactor = 0.09f;
						BBoxScaleFactor = 0.0f;

						AOBBOXVertexArray[0].Pos[0] = p0.x + BBoxScaleFactor * u0.x;
						AOBBOXVertexArray[0].Pos[1] = p0.y + BBoxScaleFactor * u0.y;
						AOBBOXVertexArray[0].Pos[2] = p0.z + BBoxScaleFactor * u0.z;
						AOBBOXVertexArray[0].Pos[3] = 1;

						AOBBOXVertexArray[1].Pos[0] = p1.x + BBoxScaleFactor * u1.x;
						AOBBOXVertexArray[1].Pos[1] = p1.y + BBoxScaleFactor * u1.y;
						AOBBOXVertexArray[1].Pos[2] = p1.z + BBoxScaleFactor * u1.z;
						AOBBOXVertexArray[1].Pos[3] = 1;

						AOBBOXVertexArray[2].Pos[0] = p2.x + BBoxScaleFactor * u2.x;
						AOBBOXVertexArray[2].Pos[1] = p2.y + BBoxScaleFactor * u2.y;
						AOBBOXVertexArray[2].Pos[2] = p2.z + BBoxScaleFactor * u2.z;
						AOBBOXVertexArray[2].Pos[3] = 1;

						AOBBOXVertexArray[3].Pos[0] = p3.x + BBoxScaleFactor * u3.x;
						AOBBOXVertexArray[3].Pos[1] = p3.y + BBoxScaleFactor * u3.y;
						AOBBOXVertexArray[3].Pos[2] = p3.z + BBoxScaleFactor * u3.z;
						AOBBOXVertexArray[3].Pos[3] = 1;

						AOBBOXVertexArray[4].Pos[0] = p4.x + BBoxScaleFactor * u4.x;
						AOBBOXVertexArray[4].Pos[1] = p4.y + BBoxScaleFactor * u4.y;
						AOBBOXVertexArray[4].Pos[2] = p4.z + BBoxScaleFactor * u4.z;
						AOBBOXVertexArray[4].Pos[3] = 1;

						AOBBOXVertexArray[5].Pos[0] = p5.x + BBoxScaleFactor * u5.x;
						AOBBOXVertexArray[5].Pos[1] = p5.y + BBoxScaleFactor * u5.y;
						AOBBOXVertexArray[5].Pos[2] = p5.z + BBoxScaleFactor * u5.z;
						AOBBOXVertexArray[5].Pos[3] = 1;

						AOBBOXVertexArray[6].Pos[0] = p6.x + BBoxScaleFactor * u6.x;
						AOBBOXVertexArray[6].Pos[1] = p6.y + BBoxScaleFactor * u6.y;
						AOBBOXVertexArray[6].Pos[2] = p6.z + BBoxScaleFactor * u6.z;
						AOBBOXVertexArray[6].Pos[3] = 1;

						AOBBOXVertexArray[7].Pos[0] = p7.x + BBoxScaleFactor * u7.x;
						AOBBOXVertexArray[7].Pos[1] = p7.y + BBoxScaleFactor * u7.y;
						AOBBOXVertexArray[7].Pos[2] = p7.z + BBoxScaleFactor * u7.z;
						AOBBOXVertexArray[7].Pos[3] = 1;
						
						glUseProgram(ShaderProgram);

						glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glUniform4f(ColorLocation, col[0], col[1], col[2], col[3]);

						glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
						glDisable(GL_CULL_FACE);

						glBindVertexArray(AOBBOXVAOid);
						glBindBuffer(GL_ARRAY_BUFFER, AOBBOXVertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &AOBBOXVertexArray[0], GL_STATIC_DRAW);

						glBindVertexArray(AOBBOXVAOid);
						glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, 0);
						glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, (GLvoid*)(4 * sizeof(GLuint)));
						glDrawElements(GL_LINES, 8, GL_UNSIGNED_INT, (GLvoid*)(8 * sizeof(GLuint)));
						glEnable(GL_CULL_FACE);

						if (drawpoints)
						{
								glUseProgram(ShaderProgram);
								glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
								glUniform4f(ColorLocation, col[0], col[1], col[2], col[3]);
								glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
								glDisable(GL_CULL_FACE);
								glBindVertexArray(AOBBOXVAOid);
								glBindBuffer(GL_ARRAY_BUFFER, AOBBOXVertexBufferObject);
								glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &AOBBOXVertexArray[0], GL_STATIC_DRAW);
								glPointSize(5.0f);
								glDrawArrays(GL_POINTS, 0, Vertices);
								glBindVertexArray(0);
								glBindBuffer(GL_ARRAY_BUFFER, 0);
								glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
								glUseProgram(0);
								glEnable(GL_CULL_FACE);
						}

						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						
					}
					
					// ---------------------------------------------------------------
					// constructors / destructors

					WireCube()
					{
						Vertices				 = 0;
						Indices					 = 0;
						AABBOXVAOid				 = 0;
						AABBOXVertexBufferObject = 0;
						AABOXIndexBufferObject   = 0;
						AOBBOXVAOid				 = 0;		// vertex array object id
						AOBBOXVertexBufferObject = 0;		// vertex buffer object
						AOBOXIndexBufferObject   = 0;		// surface index buffer object
						BBoxScaleFactor			 = 1;		// 1.005f;

						// Create the VAO for axis aligned bounding box

						CreateAACube();

						// Create the VAO for axis oriented bounding box

						CreateAOCube();

						// attach shader

						vml::shaders::GlShaderProgram *shader = vml::ShaderStore->SingleColorShader;
						ShaderProgram = shader->GetID();
						ColorLocation = shader->GetColorLocation();
						ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

					}

					~WireCube()
					{
						if (AABBOXVAOid) { glDeleteVertexArrays(1, &AABBOXVAOid); AABBOXVAOid = 0; }
						if (AABBOXVertexBufferObject) { glDeleteBuffers(1, &AABBOXVertexBufferObject); AABBOXVertexBufferObject = 0; }
						if (AABOXIndexBufferObject) { glDeleteBuffers(1, &AABOXIndexBufferObject); AABOXIndexBufferObject = 0; }
					}

			};


	} // end of debugrednering namespace

} // end of vml namespace

////////////////////////////////////////////////////////////////////////////////////////////////////////
// solid cube

namespace vml
{
	namespace debugrendering
	{

		/////////////////////////////////////////////////////////////////
		// mesh class

		class SolidCube
		{

			private:

				unsigned int					Vertices;			// Vertices for this mesh
				unsigned int					Indices;			// vbo indices for surfaces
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

					Vertices = 0;
					Indices = 0;

					// delete vbo

					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
	
				}

			// ---------------------------------------------------------------
			// vbo creation

			void CreateVBO()
			{
				std::vector<vml::debugrendering::Vertex3d> vertexarray;
				std::vector<unsigned int> surfaceindices;

				// create vbos

				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, 0.5, 0.5), glm::vec3(1, 0, 0), glm::vec2(1, 0), glm::vec4(0, 1, 0, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, 0.5, 0.5), glm::vec3(1, 0, 0), glm::vec2(1, 1), glm::vec4(0, 0, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, -0.5, 0.5), glm::vec3(1, 0, 0), glm::vec2(1, 1), glm::vec4(1, 0, 0, 1)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, -0.5, 0.5), glm::vec3(1, 0, 0), glm::vec2(1, 0), glm::vec4(1, 1, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, 0.5, 0.5), glm::vec3(1, -1, 0), glm::vec2(0, 1), glm::vec4(0, 1, 0, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, 0.5, -0.5), glm::vec3(1, -1, 0), glm::vec2(0, 0), glm::vec4(0, 0, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, -0.5, -0.5), glm::vec3(1, -1, 0), glm::vec2(0, 0), glm::vec4(1, 0, 0, 1)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, -0.5, 0.5), glm::vec3(1, -1, 0), glm::vec2(0, 1), glm::vec4(1, 1, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, 0.5, -0.5), glm::vec3(1, 1, 0), glm::vec2(0, 1), glm::vec4(0, 1, 0, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, 0.5, 0.5), glm::vec3(1, 1, 0), glm::vec2(0, 0), glm::vec4(0, 0, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, -0.5, -0.5), glm::vec3(1, 1, 0), glm::vec2(0, 1), glm::vec4(1, 0, 0, 1)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, -0.5, 0.5), glm::vec3(1, 1, 0), glm::vec2(0, 0), glm::vec4(1, 1, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, 0.5, -0.5), glm::vec3(1, 0, 0), glm::vec2(1, 1), glm::vec4(1, 1, 0, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, 0.5, -0.5), glm::vec3(1, 0, 0), glm::vec2(1, 0), glm::vec4(1, 0, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, -0.5, -0.5), glm::vec3(1, 0, 0), glm::vec2(1, 0), glm::vec4(0, 0, 0, 1)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, -0.5, -0.5), glm::vec3(1, 0, 0), glm::vec2(1, 1), glm::vec4(0, 1, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, 0.5, 0.5), glm::vec3(1, 0, 1), glm::vec2(0, 0), glm::vec4(1, 1, 0, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, 0.5, -0.5), glm::vec3(1, 0, 1), glm::vec2(0, 0), glm::vec4(0, 0, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, 0.5, -0.5), glm::vec3(1, 0, 1), glm::vec2(0, 1), glm::vec4(0, 0, 0, 1)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, 0.5, 0.5), glm::vec3(1, 0, 1), glm::vec2(0, 1), glm::vec4(1, 1, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, -0.5, 0.5), glm::vec3(1, 0, -1), glm::vec2(0, 0), glm::vec4(0, 1, 0, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(-0.5, -0.5, -0.5), glm::vec3(1, 0, -1), glm::vec2(0, 0), glm::vec4(1, 0, 1, 0)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, -0.5, -0.5), glm::vec3(1, 0, -1), glm::vec2(0, 1), glm::vec4(1, 0, 0, 1)));
				vertexarray.emplace_back(AddVertex(glm::vec3(0.5, -0.5, 0.5), glm::vec3(1, 0, -1), glm::vec2(0, 1), glm::vec4(0, 1, 1, 0)));

				Vertices = 24;

				surfaceindices.emplace_back(0);
				surfaceindices.emplace_back(2);
				surfaceindices.emplace_back(1);
				surfaceindices.emplace_back(0);
				surfaceindices.emplace_back(3);
				surfaceindices.emplace_back(2);
				surfaceindices.emplace_back(4);
				surfaceindices.emplace_back(5);
				surfaceindices.emplace_back(6);
				surfaceindices.emplace_back(4);
				surfaceindices.emplace_back(6);
				surfaceindices.emplace_back(7);
				surfaceindices.emplace_back(8);
				surfaceindices.emplace_back(9);
				surfaceindices.emplace_back(10);
				surfaceindices.emplace_back(9);
				surfaceindices.emplace_back(11);
				surfaceindices.emplace_back(10);
				surfaceindices.emplace_back(12);
				surfaceindices.emplace_back(13);
				surfaceindices.emplace_back(14);
				surfaceindices.emplace_back(12);
				surfaceindices.emplace_back(14);
				surfaceindices.emplace_back(15);
				surfaceindices.emplace_back(16);
				surfaceindices.emplace_back(18);
				surfaceindices.emplace_back(17);
				surfaceindices.emplace_back(16);
				surfaceindices.emplace_back(19);
				surfaceindices.emplace_back(18);
				surfaceindices.emplace_back(20);
				surfaceindices.emplace_back(21);
				surfaceindices.emplace_back(22);
				surfaceindices.emplace_back(20);
				surfaceindices.emplace_back(22);
				surfaceindices.emplace_back(23);

				Indices = 36;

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

				// Create the VAO

				// Map the generic vertex attributes used by the mesh's shader program to
				// the mesh's vertex data stored in the vertex buffer object.

				GLuint AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
				GLuint AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
				GLuint AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
				GLuint AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

				glGenVertexArrays(1, &VAOid);
				glBindVertexArray(VAOid);

				// Create the Vertex Buffer Object

				glGenBuffers(1, &VertexBufferObject);
				glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
				glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &vertexarray[0], GL_STATIC_DRAW);

				// Create the Index Buffer Object

				glGenBuffers(1, &IndexBufferObject);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices * sizeof(unsigned int), &surfaceindices[0], GL_STATIC_DRAW);

				// specify vertex attributes

				glEnableVertexAttribArray(AttributePosition);
				glEnableVertexAttribArray(AttributeNormal);
				glEnableVertexAttribArray(AttributeTexCoord);
				glEnableVertexAttribArray(AttributeColor);

				glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
				glVertexAttribPointer(AttributeNormal, 3, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
				glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
				glVertexAttribPointer(AttributeColor, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

				// unbinds buffers

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

			}

			// ---------------------------------------------------------------
			// vertex ,normal and color adding

			vml::debugrendering::Vertex3d AddVertex(const glm::vec3 &p,
													const glm::vec3 &n = glm::vec3(0, 0, 0),
													const glm::vec2 &uv = glm::vec2(0, 0),
													const glm::vec4 &c = glm::vec4(1, 1, 1, 1))
			{
				vml::debugrendering::Vertex3d NewVertex;

				NewVertex.Pos[0] = p.x;
				NewVertex.Pos[1] = p.y;
				NewVertex.Pos[2] = p.z;
				NewVertex.Pos[3] = 1.0f;
				NewVertex.Normal[0] = n.x;
				NewVertex.Normal[1] = n.y;
				NewVertex.Normal[2] = n.z;
				NewVertex.UV[0] = uv.x;
				NewVertex.UV[1] = uv.y;
				NewVertex.Color[0] = c.r;
				NewVertex.Color[1] = c.g;
				NewVertex.Color[2] = c.b;
				NewVertex.Color[3] = c.w;

				return NewVertex;
			}

		public:

			// ---------------------------------------------------------------
			//	query functions

			// get mesh Vertex array size

			unsigned int	  GetVertexCount()		   const { return Vertices; }				// get mesh Vertex array size
			unsigned int	  GetIndicesCount()		   const { return Indices; }				// get mesh indices array
			GLuint			  GetVAOId()			   const { return VAOid; }					// get mesh vao id
			GLuint			  GetVBOId()			   const { return VertexBufferObject; }		// get vbo id
			GLuint			  GetIBOId()			   const { return IndexBufferObject; }		// get ibo id

			// ---------------------------------------------------------------
			// constructors / destructors

			SolidCube()
			{

				Vertices = 0;
				Indices = 0;
				VAOid = 0;
				VertexBufferObject = 0;
				IndexBufferObject = 0;

				CreateVBO();

			}

			// destructor

			~SolidCube()
			{
				ReleaseAll();
			}

		};

	} // end of meshes namespace

} // end of vml namespace
