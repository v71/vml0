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
//	The above copyright notice and this permission notice shall be included in-
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// mesh class

			class CheckeredPlane
			{
				private:
	
					unsigned int			Vertices;				// Vertices for this mesh

				public:

					unsigned int					Indices;				// vbo indices for surfaces
					GLuint							VAOid;					// vertex array object id
					vml::debugrendering::Vertex3d	VertexArray[4];			// array of vertices
					unsigned int					SurfaceIndices[6];		// vbo surface indices 	
					glm::mat4						M, MV, MVP, V;
					glm::mat3						N;
					GLuint							VertexBufferObject;		// vertex buffer object
					GLuint							IndexBufferObject;		// surface index buffer object
					
					GLuint						    CheckeredModelViewProjectionMatrixLocation;
					GLuint							CheckeredViewMatrixLocation;
					GLuint							CheckeredProjectionMatrixLocation;
					GLuint							CheckeredModelMatrixLocation;
					GLuint							CheckeredNormalMatrixLocation;
					GLuint							CheckeredModelViewMatrixLocation;
					GLuint							CheckeredShaderProgram;
					GLuint							CheckeredColorLocation1;
					GLuint							CheckeredColorLocation2;
					GLuint							CheckeredCheckSize;
				
					GLuint						    CheckeredPointLightModelViewProjectionMatrixLocation;
					GLuint							CheckeredPointLightViewMatrixLocation;
					GLuint							CheckeredPointLightProjectionMatrixLocation;
					GLuint							CheckeredPointLightModelMatrixLocation;
					GLuint							CheckeredPointLightNormalMatrixLocation;
					GLuint							CheckeredPointLightModelViewMatrixLocation;
					GLuint							CheckeredPointLightShaderProgram;
					GLuint							CheckeredPointLightColorLocation1;
					GLuint							CheckeredPointLightColorLocation2;
					GLuint							CheckeredPointLightCheckSizeLocation;
					GLuint							CheckeredPointLightMaterialAmbientLocation;
					GLuint							CheckeredPointLightMaterialDiffuseLocation;
					GLuint							CheckeredPointLightMaterialSpecularLocation;
					GLuint							CheckeredPointLightMaterialShininessLocation;
					glm::vec4						CheckeredPointLightAmbient;
					glm::vec4						CheckeredPointLightDiffuse;
					glm::vec4						CheckeredPointLightSpecular;
					float							CheckeredPointLightShininess;
					GLuint							CheckeredPointLightAmbientLocation;
					GLuint							CheckeredPointLightDiffuseLocation;
					GLuint							CheckeredPointLightSpecularLocation;
					GLuint							CheckeredPointLightPositionLocation;
					GLuint							CheckeredPointLightPowerLocation;
					GLuint							CheckeredPointLightCameraSpaceLocation;
					GLuint							CheckeredPointLightKq;

					GLuint						    CheckeredDirectionalLightModelViewProjectionMatrixLocation;
					GLuint							CheckeredDirectionalLightViewMatrixLocation;
					GLuint							CheckeredDirectionalLightProjectionMatrixLocation;
					GLuint							CheckeredDirectionalLightModelMatrixLocation;
					GLuint							CheckeredDirectionalLightNormalMatrixLocation;
					GLuint							CheckeredDirectionalLightModelViewMatrixLocation;
					GLuint							CheckeredDirectionalLightShaderProgram;
					GLuint							CheckeredDirectionalLightColorLocation1;
					GLuint							CheckeredDirectionalLightColorLocation2;
					GLuint							CheckeredDirectionalLightCheckSizeLocation;
					GLuint							CheckeredDirectionalLightMaterialAmbientLocation;
					GLuint							CheckeredDirectionalLightMaterialDiffuseLocation;
					GLuint							CheckeredDirectionalLightMaterialSpecularLocation;
					GLuint							CheckeredDirectionalLightMaterialShininessLocation;
					glm::vec4						CheckeredDirectionalLightAmbient;
					glm::vec4						CheckeredDirectionalLightDiffuse;
					glm::vec4						CheckeredDirectionalLightSpecular;
					float							CheckeredDirectionalLightShininess;
					GLuint							CheckeredDirectionalLightAmbientLocation;
					GLuint							CheckeredDirectionalLightDiffuseLocation;
					GLuint							CheckeredDirectionalLightSpecularLocation;
					GLuint							CheckeredDirectionalLightDirectionLocation;
					GLuint							CheckeredDirectionalLightPowerLocation;
					GLuint							CheckeredDirectionalLightCameraSpaceLocation;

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
						return NewVertex;
					}

				public:

					// ---------------------------------------------------------------
					// simple textured quad

					void Draw(float scale, const glm::vec3 &center, unsigned int n, const glm::vec4 &c1, const glm::vec4 &c2, vml::views::View *view)
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for plane debug rendering");
						
						float *mptr = glm::value_ptr(M);
							
						mptr[0] = scale;
						mptr[1] = 0;
						mptr[2] = 0;
						mptr[3] = 0;
						mptr[4] = 0;
						mptr[5] = scale;
						mptr[6] = 0;
						mptr[7] = 0;
						mptr[8] = 0;
						mptr[9] = 0;
						mptr[10] = scale;
						mptr[11] = 0;
						mptr[12] = center.x;
						mptr[13] = center.y;
						mptr[14] = center.z;
						mptr[15] = 1;

						MV = view->GetView() * M;
						MVP = view->GetViewProjection() * M;

						glUseProgram(CheckeredShaderProgram);
						glUniformMatrix4fv(CheckeredViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
						glUniformMatrix4fv(CheckeredProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
						glUniformMatrix4fv(CheckeredModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
						glUniformMatrix4fv(CheckeredNormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
						glUniformMatrix4fv(CheckeredModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(CheckeredModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));
						glUniform1ui(CheckeredCheckSize, n);
						glUniform4f(CheckeredColorLocation1, c1.r,c1.g,c1.b,1);
						glUniform4f(CheckeredColorLocation2, c2.r,c2.g,c2.b,1);

						glBindVertexArray(VAOid);
						glDisable(GL_CULL_FACE);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);

						glEnable(GL_CULL_FACE);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);

					}
					
					// ---------------------------------------------------------------
					
					void DrawPointLit(float scale, const glm::vec3 &center, unsigned int n, const glm::vec4 &c1, const glm::vec4 &c2, vml::views::View *view, vml::lighttype::PointLight *light)
					{

						if (view == nullptr)
							vml::os::Error("Null matrix cam for plane debug rendering");
						
						// get shader

						glUseProgram(CheckeredPointLightShaderProgram);

						// Setup material parameters

						glUniform4fv(CheckeredPointLightMaterialAmbientLocation, 1, &CheckeredPointLightAmbient[0]);
						glUniform4fv(CheckeredPointLightMaterialDiffuseLocation, 1, &CheckeredPointLightDiffuse[0]);
						glUniform4fv(CheckeredPointLightMaterialSpecularLocation, 1, &CheckeredPointLightSpecular[0]);
						glUniform1f(CheckeredPointLightMaterialShininessLocation, CheckeredPointLightShininess);

						// set light

						light->CameraSpacePosition = (view->GetView()*light->Position);

						// set shader locations

						glUniform4fv(CheckeredPointLightAmbientLocation, 1, &light->Ambient[0]);
						glUniform4fv(CheckeredPointLightDiffuseLocation, 1, &light->Diffuse[0]);
						glUniform4fv(CheckeredPointLightSpecularLocation, 1, &light->Specular[0]);
						glUniform4fv(CheckeredPointLightPositionLocation, 1, &light->Position[0]);
						glUniform4fv(CheckeredPointLightCameraSpaceLocation, 1, &light->CameraSpacePosition[0]);
						glUniform1f(CheckeredPointLightPowerLocation, light->Power);
						glUniform1f(CheckeredPointLightKq, light->Kq);

						// compute matrix

						float *mptr = glm::value_ptr(M);

						mptr[0] = scale;
						mptr[1] = 0;
						mptr[2] = 0;
						mptr[3] = 0;
						mptr[4] = 0;
						mptr[5] = scale;
						mptr[6] = 0;
						mptr[7] = 0;
						mptr[8] = 0;
						mptr[9] = 0;
						mptr[10] = scale;
						mptr[11] = 0;
						mptr[12] = center.x;
						mptr[13] = center.y;
						mptr[14] = center.z;
						mptr[15] = 1;

						MV = view->GetView() * M;
						MVP = view->GetProjection() * MV;
					
						float *RootMV = glm::value_ptr(MV);

						float Determinant = 1.0f / (+ RootMV[0] * (RootMV[5] * RootMV[10] - RootMV[6] * RootMV[9])
													- RootMV[1] * (RootMV[4] * RootMV[10] - RootMV[6] * RootMV[8])
													+ RootMV[2] * (RootMV[4] * RootMV[ 9] - RootMV[5] * RootMV[8]));

						float scx = Determinant;

						float *NormalMatrix = glm::value_ptr(N);

						NormalMatrix[0] = +(RootMV[5] * RootMV[10] - RootMV[9] * RootMV[6]) * scx;
						NormalMatrix[1] = -(RootMV[4] * RootMV[10] - RootMV[8] * RootMV[6]) * scx;
						NormalMatrix[2] = +(RootMV[4] * RootMV[ 9] - RootMV[8] * RootMV[5]) * scx;
						NormalMatrix[3] = -(RootMV[1] * RootMV[10] - RootMV[9] * RootMV[2]) * scx;
						NormalMatrix[4] = +(RootMV[0] * RootMV[10] - RootMV[8] * RootMV[2]) * scx;
						NormalMatrix[5] = -(RootMV[0] * RootMV[ 9] - RootMV[8] * RootMV[1]) * scx;
						NormalMatrix[6] = +(RootMV[1] * RootMV[ 6] - RootMV[5] * RootMV[2]) * scx;
						NormalMatrix[7] = -(RootMV[0] * RootMV[ 6] - RootMV[4] * RootMV[2]) * scx;
						NormalMatrix[8] = +(RootMV[0] * RootMV[ 5] - RootMV[4] * RootMV[1]) * scx;

						glUniformMatrix4fv(CheckeredPointLightViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
						glUniformMatrix4fv(CheckeredPointLightProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
						glUniformMatrix4fv(CheckeredPointLightModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
						glUniformMatrix3fv(CheckeredPointLightNormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
						glUniformMatrix4fv(CheckeredPointLightModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(CheckeredPointLightModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));

						// set checkered board parms

						glUniform1ui(CheckeredPointLightCheckSizeLocation, n);
						glUniform4f(CheckeredPointLightColorLocation1, c1.r, c1.g, c1.b, 1);
						glUniform4f(CheckeredPointLightColorLocation2, c2.r, c2.g, c2.b, 1);

						// sets drawing mode

						glBindVertexArray(VAOid);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDisable(GL_CULL_FACE);

						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);

						glEnable(GL_CULL_FACE);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);

					}
					
					// ---------------------------------------------------------------
					
					void DrawDirectionalLit(float scale, const glm::vec3 &center, unsigned int n, const glm::vec4 &c1, const glm::vec4 &c2, vml::views::View *view, vml::lighttype::DirectionalLight *light)
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for plane debug rendering");

						// get shader

						glUseProgram(CheckeredDirectionalLightShaderProgram);
		
						// Setup material parameters

						glUniform4fv(CheckeredDirectionalLightMaterialAmbientLocation, 1, &CheckeredDirectionalLightAmbient[0]);
						glUniform4fv(CheckeredDirectionalLightMaterialDiffuseLocation, 1, &CheckeredDirectionalLightDiffuse[0]);
						glUniform4fv(CheckeredDirectionalLightMaterialSpecularLocation, 1, &CheckeredDirectionalLightSpecular[0]);
						glUniform1f(CheckeredDirectionalLightMaterialShininessLocation, CheckeredDirectionalLightShininess);

						// set light

						light->CameraSpaceDirection = glm::normalize(view->GetView()*light->Direction);

						glUniform4fv(CheckeredDirectionalLightAmbientLocation, 1, &light->Ambient[0]);
						glUniform4fv(CheckeredDirectionalLightDiffuseLocation, 1, &light->Diffuse[0]);
						glUniform4fv(CheckeredDirectionalLightSpecularLocation, 1, &light->Specular[0]);
						glUniform4fv(CheckeredDirectionalLightDirectionLocation, 1, &light->Direction[0]);
						glUniform4fv(CheckeredDirectionalLightCameraSpaceLocation, 1, &light->CameraSpaceDirection[0]);
						glUniform1f(CheckeredDirectionalLightPowerLocation, light->Power);

						// set shader locations

						// compute matrix

						float *mptr = glm::value_ptr(M);

						mptr[0] = scale;
						mptr[1] = 0;
						mptr[2] = 0;
						mptr[3] = 0;
						mptr[4] = 0;
						mptr[5] = scale;
						mptr[6] = 0;
						mptr[7] = 0;
						mptr[8] = 0;
						mptr[9] = 0;
						mptr[10] = scale;
						mptr[11] = 0;
						mptr[12] = center.x;
						mptr[13] = center.y;
						mptr[14] = center.z;
						mptr[15] = 1;

						MV = view->GetView() * M;
						MVP = view->GetProjection() * MV;

						float *RootMV = glm::value_ptr(MV);

						float Determinant = 1.0f / (+ RootMV[0] * (RootMV[5] * RootMV[10] - RootMV[6] * RootMV[9])
													- RootMV[1] * (RootMV[4] * RootMV[10] - RootMV[6] * RootMV[8])
													+ RootMV[2] * (RootMV[4] * RootMV[ 9] - RootMV[5] * RootMV[8]));

						float scx = scale * Determinant;

						float *NormalMatrix = glm::value_ptr(N);

						NormalMatrix[0] = +(RootMV[5] * RootMV[10] - RootMV[9] * RootMV[6]) * scx;
						NormalMatrix[1] = -(RootMV[4] * RootMV[10] - RootMV[8] * RootMV[6]) * scx;
						NormalMatrix[2] = +(RootMV[4] * RootMV[9] - RootMV[8] * RootMV[5]) * scx;
						NormalMatrix[3] = -(RootMV[1] * RootMV[10] - RootMV[9] * RootMV[2]) * scx;
						NormalMatrix[4] = +(RootMV[0] * RootMV[10] - RootMV[8] * RootMV[2]) * scx;
						NormalMatrix[5] = -(RootMV[0] * RootMV[9] - RootMV[8] * RootMV[1]) * scx;
						NormalMatrix[6] = +(RootMV[1] * RootMV[6] - RootMV[5] * RootMV[2]) * scx;
						NormalMatrix[7] = -(RootMV[0] * RootMV[6] - RootMV[4] * RootMV[2]) * scx;
						NormalMatrix[8] = +(RootMV[0] * RootMV[5] - RootMV[4] * RootMV[1]) * scx;

						glUniformMatrix4fv(CheckeredDirectionalLightViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
						glUniformMatrix4fv(CheckeredDirectionalLightProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
						glUniformMatrix4fv(CheckeredDirectionalLightModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
						glUniformMatrix3fv(CheckeredDirectionalLightNormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
						glUniformMatrix4fv(CheckeredDirectionalLightModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(CheckeredDirectionalLightModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));

						// set checkered board parms

						glUniform1ui(CheckeredDirectionalLightCheckSizeLocation,n);
						glUniform4f(CheckeredDirectionalLightColorLocation1, c1.r, c1.g, c1.b, 1);
						glUniform4f(CheckeredDirectionalLightColorLocation2, c2.r, c2.g, c2.b, 1);

						// sets drawing mode

						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDisable(GL_CULL_FACE);
						
						glBindVertexArray(VAOid);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						
						glEnable(GL_CULL_FACE);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						

					}

					// ---------------------------------------------------------------
					// constructors / destructors

					CheckeredPlane()
					{

						Vertices = 0;
						Indices = 0;
						VAOid = 0;
						VertexBufferObject=0;
						IndexBufferObject=0;

						M = glm::mat4(1.0f);
						N = glm::mat3(1.0f);
						V = glm::mat4(1.0f);
						MV = glm::mat4(1.0f);
						MVP = glm::mat4(1.0f);

						// vertices

						VertexArray[0] = AddVertex(glm::vec3( 1, 0,  1), glm::vec3(0, 1, 0), glm::vec2(0, 0));
						VertexArray[1] = AddVertex(glm::vec3( 1, 0, -1), glm::vec3(0, 1, 0), glm::vec2(1, 0));
						VertexArray[2] = AddVertex(glm::vec3(-1, 0, -1), glm::vec3(0, 1, 0), glm::vec2(1, 1));
						VertexArray[3] = AddVertex(glm::vec3(-1, 0,  1), glm::vec3(0, 1, 0), glm::vec2(0, 1));

						Vertices = 4;

						// indices

						SurfaceIndices[0] = 0;
						SurfaceIndices[1] = 1;
						SurfaceIndices[2] = 3;
						SurfaceIndices[3] = 1;
						SurfaceIndices[4] = 2;
						SurfaceIndices[5] = 3;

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

						glDisableVertexAttribArray(AttributePosition);
						glDisableVertexAttribArray(AttributeNormal);
						glDisableVertexAttribArray(AttributeTexCoord);
						glDisableVertexAttribArray(AttributeColor);

						vml::shaders::GlShaderProgram *shader;
						
						// no lit checkred plane shader locations

						shader= vml::ShaderStore->CheckeredShader;
						CheckeredShaderProgram = shader->GetID();
						CheckeredViewMatrixLocation = shader->GetViewMatrixLocation();
						CheckeredProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
						CheckeredModelMatrixLocation = shader->GetModelMatrixLocation();
						CheckeredNormalMatrixLocation = shader->GetNormalMatrixLocation();
						CheckeredModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
						CheckeredModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();
						CheckeredCheckSize = glGetUniformLocation(CheckeredShaderProgram, "chsize");
						CheckeredColorLocation1 = glGetUniformLocation(CheckeredShaderProgram, "col1");
						CheckeredColorLocation2 = glGetUniformLocation(CheckeredShaderProgram, "col2");

						// point lit checkred plane shader locations
						
						shader = vml::ShaderStore->CheckeredPointLightShader;
						CheckeredPointLightShaderProgram = shader->GetID();
						CheckeredPointLightViewMatrixLocation = shader->GetViewMatrixLocation();
						CheckeredPointLightProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
						CheckeredPointLightModelMatrixLocation = shader->GetModelMatrixLocation();
						CheckeredPointLightNormalMatrixLocation = shader->GetNormalMatrixLocation();
						CheckeredPointLightModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
						CheckeredPointLightModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();
						CheckeredPointLightCheckSizeLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "chsize");
						CheckeredPointLightColorLocation1 = glGetUniformLocation(CheckeredPointLightShaderProgram, "col1");
						CheckeredPointLightColorLocation2 = glGetUniformLocation(CheckeredPointLightShaderProgram, "col2");
						CheckeredPointLightMaterialAmbientLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "Material.ambient");
						CheckeredPointLightMaterialDiffuseLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "Material.diffuse");
						CheckeredPointLightMaterialSpecularLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "Material.specular");
						CheckeredPointLightAmbientLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.ambient");
						CheckeredPointLightDiffuseLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.diffuse");
						CheckeredPointLightSpecularLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.specular");
						CheckeredPointLightPositionLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.position");
						CheckeredPointLightPowerLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.power");
						CheckeredPointLightCameraSpaceLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.cameraspaceposition");
						CheckeredPointLightKq = glGetUniformLocation(CheckeredPointLightShaderProgram, "PointLight.kq");
						CheckeredPointLightMaterialShininessLocation = glGetUniformLocation(CheckeredPointLightShaderProgram, "Material.shininess");
						CheckeredPointLightAmbient = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
						CheckeredPointLightDiffuse = glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);
						CheckeredPointLightSpecular = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
						CheckeredPointLightShininess = 5.0f;

						// directional lit checkred plane shader locations

						shader = vml::ShaderStore->CheckeredDirLightShader;
						CheckeredDirectionalLightShaderProgram=shader->GetID();
						CheckeredDirectionalLightViewMatrixLocation = shader->GetViewMatrixLocation();
						CheckeredDirectionalLightProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
						CheckeredDirectionalLightModelMatrixLocation = shader->GetModelMatrixLocation();
						CheckeredDirectionalLightNormalMatrixLocation = shader->GetNormalMatrixLocation();
						CheckeredDirectionalLightModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
						CheckeredDirectionalLightModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();
						CheckeredDirectionalLightCheckSizeLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "chsize");
						CheckeredDirectionalLightColorLocation1 = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "col1");
						CheckeredDirectionalLightColorLocation2 = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "col2");
						CheckeredDirectionalLightMaterialAmbientLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "Material.ambient");
						CheckeredDirectionalLightMaterialDiffuseLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "Material.diffuse");
						CheckeredDirectionalLightMaterialSpecularLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "Material.specular");
						CheckeredDirectionalLightMaterialShininessLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "Material.shininess");
						CheckeredDirectionalLightAmbientLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "DirectionalLight.ambient");
						CheckeredDirectionalLightDiffuseLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "DirectionalLight.diffuse");
						CheckeredDirectionalLightSpecularLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "DirectionalLight.specular");
						CheckeredDirectionalLightDirectionLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "DirectionalLight.direction");
						CheckeredDirectionalLightPowerLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "DirectionalLight.power");
						CheckeredDirectionalLightCameraSpaceLocation = glGetUniformLocation(CheckeredDirectionalLightShaderProgram, "DirectionalLight.cameraspacedirection");
						CheckeredDirectionalLightAmbient = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
						CheckeredDirectionalLightDiffuse = glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);
						CheckeredDirectionalLightSpecular = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
						CheckeredDirectionalLightShininess = 5.0f;

						CheckeredDirectionalLightAmbient = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
						CheckeredDirectionalLightDiffuse = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
						CheckeredDirectionalLightSpecular = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
						CheckeredDirectionalLightShininess = 5.0f;

					}

					~CheckeredPlane()
					{
						if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
						if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					}
			};

		} // end of debugrender namespace

} // end of vml namespace
