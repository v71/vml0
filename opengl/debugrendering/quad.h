#pragma once


///////////////////////////////////////////////////////////////////////////////////
// draw a quad

namespace vml
{
	namespace debugrendering
	{

			/////////////////////////////////////////////////////////////////
			// mesh class

			class Quad
			{
				private:

					unsigned int					Vertices;				// Vertices for this mesh
					unsigned int					Indices;				// vbo indices for surfaces
					GLuint							VAOid;					// vertex array object id
					GLuint							VertexBufferObject;		// vertex buffer object
					GLuint							IndexBufferObject;		// surface index buffer object
					vml::debugrendering::Vertex3d	VertexArray[4];			// array of vertices
					unsigned int					SurfaceIndices[6];		// vbo surface indices 	
					glm::mat4						M, MV, MVP, V;
					glm::mat3						N;
					GLuint						    SingleColorModelViewProjectionMatrixLocation;
					GLuint							SingleColorViewMatrixLocation;
					GLuint							SingleColorProjectionMatrixLocation;
					GLuint							SingleColorModelMatrixLocation;
					GLuint							SingleColorNormalMatrixLocation;
					GLuint							SingleColorModelViewMatrixLocation;
					GLuint							SingleColorShaderProgram;
					GLuint							SingleColorColorLocation;
					GLuint						    PerVertexModelViewProjectionMatrixLocation;
					GLuint							PerVertexViewMatrixLocation;
					GLuint							PerVertexProjectionMatrixLocation;
					GLuint							PerVertexModelMatrixLocation;
					GLuint							PerVertexNormalMatrixLocation;
					GLuint							PerVertexModelViewMatrixLocation;
					GLuint							PerVertexShaderProgram;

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

					void Draw(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c, const glm::vec3 &d,
							  const glm::vec4 &col,
							  vml::views::View *view)
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");

						MVP = view->GetViewProjection() * M;
						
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
				
						glUseProgram(SingleColorShaderProgram);
						glUniformMatrix4fv(SingleColorViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
						glUniformMatrix4fv(SingleColorProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
						glUniformMatrix4fv(SingleColorModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
						glUniformMatrix4fv(SingleColorNormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
						glUniformMatrix4fv(SingleColorModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(SingleColorModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));
						glUniform4f(SingleColorColorLocation, col[0], col[1], col[2], col[3]);
						glBindVertexArray(VAOid);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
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
					
					void Draw(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c, const glm::vec3 &d,
							  const glm::vec4 &c1, const glm::vec4 &c2, const glm::vec4 &c3, const glm::vec4 &c4,
							  vml::views::View *view)
					{
						if (view == nullptr)
							vml::os::Error("Null matrix cam for sphere rendering");
						
						MVP = view->GetViewProjection() * M;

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

						VertexArray[3].Pos[0] = d.x;
						VertexArray[3].Pos[1] = d.y;
						VertexArray[3].Pos[2] = d.z;
						VertexArray[3].Pos[3] = 1;

						VertexArray[3].Color[0] = c4.x;
						VertexArray[3].Color[1] = c4.y;
						VertexArray[3].Color[2] = c4.z;
						VertexArray[3].Color[3] = 1;

						glUseProgram(PerVertexShaderProgram);
						glUniformMatrix4fv(PerVertexViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
						glUniformMatrix4fv(PerVertexProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
						glUniformMatrix4fv(PerVertexModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
						glUniformMatrix4fv(PerVertexNormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
						glUniformMatrix4fv(PerVertexModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
						glUniformMatrix4fv(PerVertexModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));
						glBindVertexArray(VAOid);
						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
						glDisable(GL_CULL_FACE);
						glDrawElements(GL_TRIANGLES, Indices, GL_UNSIGNED_INT, 0);
						glBindVertexArray(0);
						glEnable(GL_CULL_FACE);

						glBindVertexArray(0);
						glBindBuffer(GL_ARRAY_BUFFER, 0);
						glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
						glUseProgram(0);
						
					}
					
					// ---------------------------------------------------------------
					// constructors / destructors

					Quad()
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

						VertexArray[0] = AddVertex(glm::vec3(-1, -1, 0));
						VertexArray[1] = AddVertex(glm::vec3( 1, -1, 0));
						VertexArray[2] = AddVertex(glm::vec3(-1,  1, 0));
						VertexArray[3] = AddVertex(glm::vec3( 1,  1, 0));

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

						vml::shaders::GlShaderProgram *shader;

						// get single color shader locations

						shader = vml::ShaderStore->SingleColorShader;

						SingleColorShaderProgram					 = shader->GetID();
						SingleColorColorLocation					 = shader->GetColorLocation();
						SingleColorViewMatrixLocation                = shader-> GetViewMatrixLocation();
						SingleColorProjectionMatrixLocation          = shader->GetProjectionMatrixLocation();
						SingleColorModelMatrixLocation               = shader->GetModelMatrixLocation();
						SingleColorNormalMatrixLocation              = shader->GetNormalMatrixLocation();
						SingleColorModelViewMatrixLocation           = shader->GetModelViewMatrixLocation();
						SingleColorModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

						// get colored shader locations

						shader = vml::ShaderStore->ColorShader;

						PerVertexShaderProgram                     = shader->GetID();
						PerVertexViewMatrixLocation                = shader->GetViewMatrixLocation();
						PerVertexProjectionMatrixLocation          = shader->GetProjectionMatrixLocation();
						PerVertexModelMatrixLocation               = shader->GetModelMatrixLocation();
						PerVertexNormalMatrixLocation              = shader->GetNormalMatrixLocation();
						PerVertexModelViewMatrixLocation           = shader->GetModelViewMatrixLocation();
						PerVertexModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

					}

					~Quad()
					{
						if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
						if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					}

			};

	} // end of meshes namespace

} // end of vml namespace
