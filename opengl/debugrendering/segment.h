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
// draw a segmetn given two points

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// mesh class

			class Segment
			{
				private:

					unsigned int					Vertices;				// Vertices for this mesh
					unsigned int					Indices;				// vbo indices for surfaces
					GLuint							VAOid;					// vertex array object id
					GLuint							VertexBufferObject;		// vertex buffer object
					GLuint							IndexBufferObject;		// surface index buffer object
					vml::debugrendering::Vertex3d	VertexArray[2];			// array of vertices
					unsigned int					SurfaceIndices[2];		// vbo surface indices 	

					GLuint						    ModelViewProjectionMatrixLocation;
					GLuint							ViewMatrixLocation;
					GLuint							ProjectionMatrixLocation;
					GLuint							ModelMatrixLocation;
					GLuint							NormalMatrixLocation;
					GLuint							ModelViewMatrixLocation;
					GLuint							ShaderProgram;
					GLuint							ColorLocation;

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
					// axis aligned bounding box drawing

					void Draw(const glm::vec3 &a, const glm::vec3 &b,
							  const glm::vec4 &col1,
							  const glm::vec4 &col2,
							  vml::views::View *view,
							  bool drawpoints = true)
					{

						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");

						glm::mat4 m;

						float *mptr = glm::value_ptr(m);

						// scale parent matrix

						mptr[0] = 1;
						mptr[1] = 0;
						mptr[2] = 0;
						mptr[3] = 0;
						mptr[4] = 0;
						mptr[5] = 1;
						mptr[6] = 0;
						mptr[7] = 0;
						mptr[8] = 0;
						mptr[9] = 0;
						mptr[10] = 1;
						mptr[11] = 0;
						mptr[12] = 0;
						mptr[13] = 0;
						mptr[14] = 0;
						mptr[15] = 1;

						glm::mat4 mvp = view->GetViewProjection() * m;

						// Use debug shader

						glUseProgram(ShaderProgram);

						VertexArray[0].Pos[0] = a.x;
						VertexArray[0].Pos[1] = a.y;
						VertexArray[0].Pos[2] = a.z;
						VertexArray[0].Pos[3] = 1;

						VertexArray[1].Pos[0] = b.x;
						VertexArray[1].Pos[1] = b.y;
						VertexArray[1].Pos[2] = b.z;
						VertexArray[1].Pos[3] = 1;

						glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glUniform4f(ColorLocation, col1[0], col1[1], col1[2], col1[3]);
						glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
						glDisable(GL_CULL_FACE);

						glBindVertexArray(VAOid);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
						glDrawArrays(GL_LINES, 0, Vertices);
						glEnable(GL_CULL_FACE);

						if (drawpoints)
						{

							glUseProgram(ShaderProgram);
							glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
							glUniform4f(ColorLocation, col2[0], col2[1], col2[2], col2[3]);
							glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
							glDisable(GL_CULL_FACE);
							glBindVertexArray(VAOid);
							glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
							glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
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
					// constructors / destructors

					Segment()
					{
						Vertices = 0;
						Indices = 0;
						VAOid = 0;
						VertexBufferObject = 0;
						IndexBufferObject = 0;

						// vertices

						VertexArray[0] = AddVertex(glm::vec3(0, 0, 0));
						VertexArray[1] = AddVertex(glm::vec3(1, 1, 1));

						Vertices = 2;

						// indices

						SurfaceIndices[0] = 0;
						SurfaceIndices[1] = 1;

						Indices = 2;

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

						vml::shaders::GlShaderProgram *shader = vml::ShaderStore->SingleColorShader;

						ShaderProgram = shader->GetID();
						ColorLocation = glGetUniformLocation(ShaderProgram, "Color");
						ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

					}

					~Segment()
					{
						if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
						if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					}

			};

		} // end of debugrednering namespace

} // end of vml namespace
