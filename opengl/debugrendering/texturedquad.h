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
// draw a textured quad

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// mesh class

			class TexturedQuad
			{
				private:

					unsigned int					Vertices;				// Vertices for this mesh
					unsigned int					Indices;				// vbo indices for surfaces
					GLuint							VAOid;					// vertex array object id
					GLuint							VertexBufferObject;		// vertex buffer object
					GLuint							IndexBufferObject;		// surface index buffer object
					vml::debugrendering::Vertex3d	VertexArray[4];			// array of vertices
					unsigned int					SurfaceIndices[6];		// vbo surface indices 	
					GLuint							ShaderProgram;
					GLuint							ViewMatrixLocation;
					GLuint							ProjectionMatrixLocation;
					GLuint							ModelMatrixLocation;
					GLuint							NormalMatrixLocation;
					GLuint							ModelViewMatrixLocation;
					GLuint							ModelViewProjectionMatrixLocation;
					glm::mat4						M, MV, MVP, V;
					glm::mat3						N;

					// ---------------------------------------------------------------
					// vertex ,normal and color adding

					vml::debugrendering::Vertex3d AddVertex(const glm::vec3 &p,
															const glm::vec3 &n = glm::vec3(0, 0, 0),
															const glm::vec2 &uv = glm::vec2(0, 0),
															const glm::vec4 &c = glm::vec4(1, 1, 1, 1))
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

				public:

					// ---------------------------------------------------------------
					//

					void Draw(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c, const glm::vec3 &d,
							  const GLuint textureid,
							  vml::views::View *view)
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");
						
						VertexArray[0].Pos[0] = a.x;
						VertexArray[0].Pos[1] = a.y;
						VertexArray[0].Pos[2] = a.z;
						VertexArray[0].Pos[3] = 1;

						VertexArray[1].Pos[0] = b.x;
						VertexArray[1].Pos[1] = b.y;
						VertexArray[1].Pos[2] = b.z;
						VertexArray[1].Pos[3] = 1;

						VertexArray[2].Pos[0] = c.x;
						VertexArray[2].Pos[1] = c.y;
						VertexArray[2].Pos[2] = c.z;
						VertexArray[2].Pos[3] = 1;

						VertexArray[3].Pos[0] = d.x;
						VertexArray[3].Pos[1] = d.y;
						VertexArray[3].Pos[2] = d.z;
						VertexArray[3].Pos[3] = 1;

						MVP = view->GetViewProjection() * M;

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
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDisable(GL_CULL_FACE);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						glEnable(GL_CULL_FACE);
						glBindTexture(GL_TEXTURE_2D, 0);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);

					}

					// ---------------------------------------------------------------
					//

					void DrawOrtho(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c, const glm::vec3 &d,
								   const GLuint textureid,
								   vml::views::View *view)
					{

						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");

						float width = view->GetViewPortWidth();
						float height = view->GetViewPortHeight();

						VertexArray[0].Pos[0] = d.x;
						VertexArray[0].Pos[1] = height - d.y;
						VertexArray[0].Pos[2] = d.z;
						VertexArray[0].Pos[3] = 1;

						VertexArray[1].Pos[0] = c.x;
						VertexArray[1].Pos[1] = height - c.y;
						VertexArray[1].Pos[2] = c.z;
						VertexArray[1].Pos[3] = 1;

						VertexArray[2].Pos[0] = b.x;
						VertexArray[2].Pos[1] = height - b.y;
						VertexArray[2].Pos[2] = b.z;
						VertexArray[2].Pos[3] = 1;

						VertexArray[3].Pos[0] = a.x;
						VertexArray[3].Pos[1] = height-a.y;
						VertexArray[3].Pos[2] = a.z;
						VertexArray[3].Pos[3] = 1;

						MVP = view->GetViewProjection() * M;

						float *m = glm::value_ptr(M);

						m[0] = 1;
						m[1] = 0;
						m[2] = 0;
						m[3] = 0;

						m[4] = 0;
						m[5] = 1;
						m[6] = 0;
						m[7] = 0;

						m[8] = 0;
						m[9] = 0;
						m[10] = 1;
						m[11] = 0;

						m[12] = 0;
						m[13] = 0;
						m[14] = 0;
						m[15] = 1;

						glm::mat4 projMat = glm::ortho(0.f, width, 0.f, height, -1.f, 1.f);

						MVP = projMat * M;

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
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDisable(GL_CULL_FACE);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						glEnable(GL_CULL_FACE);
						glBindTexture(GL_TEXTURE_2D, 0);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
					}

					// ---------------------------------------------------------------
					// constructors / destructors

					TexturedQuad()
					{
						Vertices = 0;
						Indices = 0;
						VAOid = 0;
						VertexBufferObject = 0;
						IndexBufferObject = 0;

						M = glm::mat4(1.0f);
						N = glm::mat3(1.0f);
						V = glm::mat4(1.0f);
						MV = glm::mat4(1.0f);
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

						glBindTexture(GL_TEXTURE_2D, 0);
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

					~TexturedQuad()
					{
						if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
						if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					}

			};

		} // end of debugrednering namespace

} // end of vml namespace

