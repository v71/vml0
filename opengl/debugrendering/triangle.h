#pragma once


///////////////////////////////////////////////////////////////////////////////////
// draw a triangle 

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// mesh class

			class Triangle
			{
				private:
						
					unsigned int					Vertices;					// Vertices for this mesh
					unsigned int					Indices;					// vbo indices for surfaces
					GLuint							VAOid;						// vertex array object id
					GLuint							VertexBufferObject;			// vertex buffer object
					GLuint							IndexBufferObject;			// surface index buffer object
					vml::debugrendering::Vertex3d	VertexArray[3];				// array of vertices
					unsigned int				    SurfaceIndices[3];			// vbo surface indices 	
					GLuint							SingleColorShaderProgram;
					GLuint							SingleColorLocation;
					GLuint							SingleModelViewProjectionMatrixLocation;
					GLuint							PerVertexColorShaderProgram;
					GLuint							PerVertexModelViewProjectionMatrixLocation;
					GLuint							TexturedShaderProgram;
					GLuint							TexturedModelViewProjectionMatrixLocation;

				public:

					// ---------------------------------------------------------------
					// draw a solid triangle

					void Draw(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c,
							  const glm::vec4 &col,
							  vml::views::View *view)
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

						glUseProgram(SingleColorShaderProgram);
						glUniformMatrix4fv(SingleModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glUniform4f(SingleColorLocation, col[0], col[1], col[2], col[3]);
						glBindVertexArray(VAOid);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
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
					// draw a wire triangle

					void DrawWire(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c,
								  const glm::vec4 &col,
								  vml::views::View *view)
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

						glUseProgram(SingleColorShaderProgram);
						glUniformMatrix4fv(SingleModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glUniform4f(SingleColorLocation, col[0], col[1], col[2], col[3]);
						glBindVertexArray(VAOid);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
						glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
						glDisable(GL_CULL_FACE);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						glEnable(GL_CULL_FACE);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);

					}

					// ---------------------------------------------------------------
					// draw a colored triangle

					void Draw(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c,
							  const glm::vec4 &c1, const glm::vec4 &c2, const glm::vec4 &c3,
							  vml::views::View *view)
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

						VertexArray[0].Pos[0] = a.x;
						VertexArray[0].Pos[1] = a.y;
						VertexArray[0].Pos[2] = a.z;
						VertexArray[0].Pos[3] = 1;

						VertexArray[0].Color[0] = c1.x;
						VertexArray[0].Color[1] = c1.y;
						VertexArray[0].Color[2] = c1.z;
						VertexArray[0].Color[3] = 1;

						VertexArray[1].Pos[0] = b.x;
						VertexArray[1].Pos[1] = b.y;
						VertexArray[1].Pos[2] = b.z;
						VertexArray[1].Pos[3] = 1;

						VertexArray[1].Color[0] = c2.x;
						VertexArray[1].Color[1] = c2.y;
						VertexArray[1].Color[2] = c2.z;
						VertexArray[1].Color[3] = 1;
						
						VertexArray[2].Pos[0] = c.x;
						VertexArray[2].Pos[1] = c.y;
						VertexArray[2].Pos[2] = c.z;
						VertexArray[2].Pos[3] = 1;

						VertexArray[2].Color[0] = c3.x;
						VertexArray[2].Color[1] = c3.y;
						VertexArray[2].Color[2] = c3.z;
						VertexArray[2].Color[3] = 1;

						glUseProgram(PerVertexColorShaderProgram);
						glUniformMatrix4fv(PerVertexModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));

						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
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
					// draw a colored triangle

					void DrawTextured(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c,
									  const glm::vec2 &uv1, const glm::vec2 &uv2, const glm::vec2 &uv3,
									  GLuint textureid,
									  vml::views::View *view)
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

						VertexArray[0].Pos[0] = a.x;
						VertexArray[0].Pos[1] = a.y;
						VertexArray[0].Pos[2] = a.z;
						VertexArray[0].Pos[3] = 1;

						VertexArray[0].UV[0] = uv1.x;
						VertexArray[0].UV[1] = uv1.y;

						VertexArray[1].Pos[0] = b.x;
						VertexArray[1].Pos[1] = b.y;
						VertexArray[1].Pos[2] = b.z;
						VertexArray[1].Pos[3] = 1;

						VertexArray[1].UV[0] = uv2.x;
						VertexArray[1].UV[1] = uv2.y;

						VertexArray[2].Pos[0] = c.x;
						VertexArray[2].Pos[1] = c.y;
						VertexArray[2].Pos[2] = c.z;
						VertexArray[2].Pos[3] = 1;

						VertexArray[2].UV[0] = uv3.x;
						VertexArray[2].UV[1] = uv3.y;

						/*
						glUseProgram(PerVertexColorShaderProgram);
						glUniformMatrix4fv(PerVertexModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glBindVertexArray(VAOid);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						*/

						glUseProgram(TexturedShaderProgram);
					//	glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
					//	glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
					//	glUniformMatrix4fv(ModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
					//	glUniformMatrix4fv(NormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
					//	glUniformMatrix4fv(ModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(TexturedModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvp));
						glActiveTexture(GL_TEXTURE0);
						glBindTexture(GL_TEXTURE_2D, textureid);
						glUniform1i(glGetUniformLocation(TexturedShaderProgram, "TextureSampler"), 0);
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

					Triangle()
					{
						Vertices = 0;
						Indices = 0;
						VAOid = 0;
						VertexBufferObject = 0;
						IndexBufferObject = 0;

						// vertices
					
						VertexArray[0].Pos[0]    = -1;
						VertexArray[0].Pos[1]    =  0;
						VertexArray[0].Pos[2]    =  0;
						VertexArray[0].Pos[3]    =  1;
						VertexArray[0].Normal[0] =  0;
						VertexArray[0].Normal[1] =  0;
						VertexArray[0].Normal[2] =  1;
						VertexArray[0].UV[0]     =  0;
						VertexArray[0].UV[1]     =  0;
						VertexArray[0].Color[0]  =  0;
						VertexArray[0].Color[1]  =  0;
						VertexArray[0].Color[2]  =  0;
						VertexArray[0].Color[3]  =  1;

						VertexArray[1].Pos[0]    = 1;
						VertexArray[1].Pos[1]    = 0;
						VertexArray[1].Pos[2]    = 0;
						VertexArray[1].Pos[3]    = 1;
						VertexArray[1].Normal[0] = 0;
						VertexArray[1].Normal[1] = 0;
						VertexArray[1].Normal[2] = 1;
						VertexArray[1].UV[0]     = 1;
						VertexArray[1].UV[1]     = 0;
						VertexArray[1].Color[0]  = 0;
						VertexArray[1].Color[1]  = 0;
						VertexArray[1].Color[2]  = 0;
						VertexArray[1].Color[3]  = 1;

						VertexArray[2].Pos[0]    = 0;
						VertexArray[2].Pos[1]    = 1;
						VertexArray[2].Pos[2]    = 0;
						VertexArray[2].Pos[3]    = 1;
						VertexArray[2].Normal[0] = 0;
						VertexArray[2].Normal[1] = 0;
						VertexArray[2].Normal[2] = 1;
						VertexArray[2].UV[0]     = 0;
						VertexArray[2].UV[1]     = 1;
						VertexArray[2].Color[0]  = 0;
						VertexArray[2].Color[1]  = 0;
						VertexArray[2].Color[2]  = 0;
						VertexArray[2].Color[3]  = 1;

						Vertices = 3;

						// indices

						SurfaceIndices[0] = 0;
						SurfaceIndices[1] = 1;
						SurfaceIndices[2] = 2;

						Indices = 3;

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

						vml::shaders::GlShaderProgram *shader;

						shader= vml::ShaderStore->SingleColorShader;
						SingleColorShaderProgram = shader->GetID();
						SingleColorLocation = shader->GetColorLocation();
						SingleModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

						shader = vml::ShaderStore->ColorShader;
						PerVertexColorShaderProgram = shader->GetID();
						PerVertexModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

						shader = vml::ShaderStore->TextureShader;
						TexturedShaderProgram = shader->GetID();
						TexturedModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

					}

					~Triangle()
					{
						if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
						if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					}

			};

		} // end of debugrednering namespace

} // end of vml namespace
