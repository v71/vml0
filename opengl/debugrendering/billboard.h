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

///////////////////////////////////////////////////////////////////////////////////
// draw a textured quad called billboard , since the model matrix is always
// pointing towards the viewer

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// mesh class

			class BillBoard
			{
				private:

					unsigned int					Vertices;				// Vertices for this mesh
					unsigned int					Indices;				// vbo indices for surfaces
					GLuint							VAOid;					// vertex array object id
					GLuint							VertexBufferObject;		// vertex buffer object
					GLuint							IndexBufferObject;		// surface index buffer object
					vml::debugrendering::Vertex3d	VertexArray[4];			// array of vertices
					unsigned int					SurfaceIndices[6];		// vbo surface indices 	
					glm::mat4						M,MV,MVP,V;
					glm::mat3						N;
					GLuint						    ModelViewProjectionMatrixLocation;
					GLuint							ViewMatrixLocation;
					GLuint							ProjectionMatrixLocation;
					GLuint							ModelMatrixLocation;
					GLuint							NormalMatrixLocation;
					GLuint							ModelViewMatrixLocation;
					GLuint							ShaderProgram;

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

					void Draw(const float scale,
							  const glm::vec3 &center,
							  const GLuint textureid,
							  vml::views::View *view)
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");
							
						// compute matrix

						const float *v = view->GetVptr();
						float *mv = glm::value_ptr(MV);
						
						// Row1

						mv[0] = scale;
						mv[1] = 0;
						mv[2] = 0;
						mv[3] = scale*v[3];

						// Row2

						mv[4] = 0;
						mv[5] = scale;
						mv[6] = 0;
						mv[7] = scale*v[7];

						// Row3

						mv[8] = 0;
						mv[9] = 0;
						mv[10] = scale;
						mv[11] = scale*v[11];

						// Row 4

						mv[12] = center.x * v[0] + center.y * v[4] + center.z * v[8] + v[12];
						mv[13] = center.x * v[1] + center.y * v[5] + center.z * v[9] + v[13];
						mv[14] = center.x * v[2] + center.y * v[6] + center.z * v[10] + v[14];
						mv[15] = center.x * v[3] + center.y * v[7] + center.z * v[11] + v[15];

						MVP = view->GetProjection() * MV;
						
						vml::shaders::GlShaderProgram *shader = vml::ShaderStore->TextureShader;

						glUseProgram(ShaderProgram);
						
						glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
						glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
						glUniformMatrix4fv(ModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
						glUniformMatrix4fv(NormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
						glUniformMatrix4fv(ModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));

						glActiveTexture(GL_TEXTURE0);
						glBindTexture(GL_TEXTURE_2D, textureid);
						glUniform1i(glGetUniformLocation(ShaderProgram, "TextureSampler"), 0);
						glBindVertexArray(VAOid);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDisable(GL_CULL_FACE);
						glEnable(GL_BLEND);
						glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						glEnable(GL_CULL_FACE);
						glDisable(GL_BLEND);
						
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						
					}

					// ---------------------------------------------------------------
					// constructors / destructors

					BillBoard()
					{
						Vertices = 0;
						Indices = 0;
						VAOid = 0;
						VertexBufferObject = 0;
						IndexBufferObject = 0;
						
						M   = glm::mat4(1.0f);
						N   = glm::mat3(1.0f);
						V   = glm::mat4(1.0f);
						MV  = glm::mat4(1.0f);
						MVP = glm::mat4(1.0f);
											
						// vertices

						VertexArray[0] = AddVertex(glm::vec3(-1,  1, 0), glm::vec3(0, 0, 1), glm::vec2(0, 0));
						VertexArray[1] = AddVertex(glm::vec3( 1,  1, 0), glm::vec3(0, 0, 1), glm::vec2(1, 0));
						VertexArray[2] = AddVertex(glm::vec3( 1, -1, 0), glm::vec3(0, 0, 1), glm::vec2(1, 1));
						VertexArray[3] = AddVertex(glm::vec3(-1, -1, 0), glm::vec3(0, 0, 1), glm::vec2(0, 1));

						Vertices = 4;
						
						// indices

						SurfaceIndices[0] = 2;
						SurfaceIndices[1] = 1;
						SurfaceIndices[2] = 0;
						SurfaceIndices[3] = 3;
						SurfaceIndices[4] = 2;
						SurfaceIndices[5] = 0;

						Indices = 6;

						// Create the VAO

						glGenVertexArrays(1, &VAOid);
						glBindVertexArray(VAOid);

						// Create the Vertex Buffer Object 

						glGenBuffers(1, &VertexBufferObject);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

						// Create the Index Buffer Object 

						glGenBuffers(1, &IndexBufferObject);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
						glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices * sizeof(GLuint), &SurfaceIndices[0], GL_STATIC_DRAW);

						// Map the generic vertex attributes used by the mesh's shader program to
						// the mesh's vertex data stored in the vertex buffer object.

						GLuint AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
						GLuint AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
						GLuint AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
						GLuint AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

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

						vml::shaders::GlShaderProgram *shader = vml::ShaderStore->TextureShader;

						ShaderProgram = shader->GetID();
						ViewMatrixLocation = shader->GetViewMatrixLocation();
						ProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
						ModelMatrixLocation = shader->GetModelMatrixLocation();
						NormalMatrixLocation = shader->GetNormalMatrixLocation();
						ModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
						ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

					}

					~BillBoard()
					{
						if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
						if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					}

			};

		} // end of debugrednering namespace

} // end of vml namespace
