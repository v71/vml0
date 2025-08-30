#pragma once


namespace fa2040
{

	/////////////////////////////////////////////////////////////////
	// mesh class

	class HudRing
	{
		private:

			GLuint					VAOid;					// vertex array object id
			GLuint					VertexBufferObject;		// vertex buffer object
			GLuint					IndexBufferObject;		// surface index buffer object
			GLuint					ShaderProgram;
			GLuint					ViewMatrixLocation;
			GLuint					ProjectionMatrixLocation;
			GLuint					ModelMatrixLocation;
			GLuint					NormalMatrixLocation;
			GLuint					ModelViewMatrixLocation;
			GLuint					ModelViewProjectionMatrixLocation;
			GLuint					AngleLocation;
			glm::mat4				M, MV, MVP, V;
			glm::mat3				N;
			float					Angle;
			float					AngleStep;
			vml::textures::Texture *Texture1;
			vml::textures::Texture *Texture2;

		public:

			bool					Opaque;

			// ---------------------------------------------------------------
			//

			void IncAngle()
			{
				Angle += AngleStep;
				float x = Angle;
				x = fmod(x, vml::math::PIMUL2 + AngleStep);
				if (x < 0) x += vml::math::PIMUL2 + AngleStep;
				Angle = x;
			}

			void DecAngle()
			{
				Angle -= AngleStep;
				float x = Angle;
				x = fmod(x, vml::math::PIMUL2 + AngleStep);
				if (x < 0) x += vml::math::PIMUL2 + AngleStep;
				Angle = x;
			}

			float GetAngle() const { return Angle; }

			void SetAngleStep(const float angle)
			{
				AngleStep = angle*vml::math::DEGTORAD;
			}

			// ---------------------------------------------------------------
			//

			void DrawOrtho(const glm::vec3 &scale, const glm::vec3 &pos, vml::views::View *view)
			{

				if (view == nullptr)
					vml::os::Error("Null matrix cam for ortho rendering");

				float width = view->GetViewPortWidth();
				float height = view->GetViewPortHeight();

				float *m = glm::value_ptr(M);
				
				m[0] = scale.x;
				m[1] = 0;
				m[2] = 0;
				m[3] = 0;

				m[4] = 0;
				m[5] = -scale.y;
				m[6] = 0;
				m[7] = 0;

				m[8] = 0;
				m[9] = 0;
				m[10] = 1;
				m[11] = 0;

				m[12] = pos.x;
				m[13] = -pos.y + height;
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
				glUniform1f(AngleLocation, Angle);

				// draw 

				glActiveTexture(GL_TEXTURE0);
				glBindTexture(GL_TEXTURE_2D, Texture1->GetID());
				glActiveTexture(GL_TEXTURE0 + 1);
				glBindTexture(GL_TEXTURE_2D, Texture2->GetID());

				glBindVertexArray(VAOid);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glDisable(GL_CULL_FACE);
				glEnable(GL_BLEND);
				glDisable(GL_DEPTH_TEST);
				
				if  (!Opaque) glBlendFunc(GL_SRC_ALPHA, GL_ONE);
					else
				glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

				glDepthMask(GL_FALSE);

				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

				glDepthMask(GL_TRUE);
				glEnable(GL_DEPTH_TEST);
				glEnable(GL_CULL_FACE);
				glDisable(GL_BLEND);

				glBindTexture(GL_TEXTURE_2D, 0);
				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
			}

			// ---------------------------------------------------------------
			// constructors / destructors

			HudRing(const std::string &text1, const std::string &text2)
			{
				VAOid              = 0;
				VertexBufferObject = 0;
				IndexBufferObject  = 0;
				Opaque			   = 0;

				M   = glm::mat4(1.0f);
				N   = glm::mat3(1.0f);
				V   = glm::mat4(1.0f);
				MV  = glm::mat4(1.0f);
				MVP = glm::mat4(1.0f);

				// vertices

				vml::meshes::Vertex3d	VertexArray[4];

				VertexArray[0].Pos[0]    = -0.5f;
				VertexArray[0].Pos[1]    =  0.5f;
				VertexArray[0].Pos[2]    =  0.0f;
				VertexArray[0].Pos[3]    =  1.0f;
				VertexArray[0].Normal[0] = 0.0f;
				VertexArray[0].Normal[1] = 0.0f;
				VertexArray[0].Normal[2] = 0.0f;
				VertexArray[0].Color[0]  = 0.0f;
				VertexArray[0].Color[1]  = 0.0f;
				VertexArray[0].Color[2]  = 0.0f;
				VertexArray[0].Color[3]  = 0.0f;
				VertexArray[0].UV[0]     = 0.0f;
				VertexArray[0].UV[1]     = 0.0f;

				VertexArray[1].Pos[0]    =  0.5f;
				VertexArray[1].Pos[1]    =  0.5f;
				VertexArray[1].Pos[2]    =  0.0f;
				VertexArray[1].Pos[3]    =  1.0f;
				VertexArray[1].Normal[0] =  0.0f;
				VertexArray[1].Normal[1] =  0.0f;
				VertexArray[1].Normal[2] =  0.0f;
				VertexArray[1].Color[0]  =  0.0f;
				VertexArray[1].Color[1]  =  0.0f;
				VertexArray[1].Color[2]  =  0.0f;
				VertexArray[1].Color[3]  =  0.0f;
				VertexArray[1].UV[0]     =  1.0f;
				VertexArray[1].UV[1]     =  0.0f;

				VertexArray[2].Pos[0]    =  0.5f;
				VertexArray[2].Pos[1]    = -0.5f;
				VertexArray[2].Pos[2]    =  0.0f;
				VertexArray[2].Pos[3]    =  1.0f;
				VertexArray[2].Normal[0] =  0.0f;
				VertexArray[2].Normal[1] =  0.0f;
				VertexArray[2].Normal[2] =  0.0f;
				VertexArray[2].Color[0]  =  0.0f;
				VertexArray[2].Color[1]  =  0.0f;
				VertexArray[2].Color[2]  =  0.0f;
				VertexArray[2].Color[3]  =  0.0f;
				VertexArray[2].UV[0]     =  1.0f;
				VertexArray[2].UV[1]     =  1.0f;

				VertexArray[3].Pos[0]    = -0.5f;
				VertexArray[3].Pos[1]    = -0.5f;
				VertexArray[3].Pos[2]    =  0.0f;
				VertexArray[3].Pos[3]    =  1.0f;
				VertexArray[3].Normal[0] =  0.0f;
				VertexArray[3].Normal[1] =  0.0f;
				VertexArray[3].Normal[2] =  0.0f;
				VertexArray[3].Color[0]  =  0.0f;
				VertexArray[3].Color[1]  =  0.0f;
				VertexArray[3].Color[2]  =  0.0f;
				VertexArray[3].Color[3]  =  0.0f;
				VertexArray[3].UV[0]     =  0.0f;
				VertexArray[3].UV[1]     =  1.0f;

				// indices

				GLuint SurfaceIndices[6];

				SurfaceIndices[0] = 2;
				SurfaceIndices[1] = 1;
				SurfaceIndices[2] = 0;
				SurfaceIndices[3] = 3;
				SurfaceIndices[4] = 2;
				SurfaceIndices[5] = 0;

				Angle = 0;
				AngleStep = vml::math::DEGTORAD;

				// load textures

				Texture1 = vml::TextureStore->Load(text1, nullptr);
				Texture2 = vml::TextureStore->Load(text2, nullptr);

				// Create the VAO

				glGenVertexArrays(1, &VAOid);
				glBindVertexArray(VAOid);

				// Create the Vertex Buffer Object 

				glGenBuffers(1, &VertexBufferObject);
				glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
				glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

				// Create the Index Buffer Object 

				glGenBuffers(1, &IndexBufferObject);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(GLuint), &SurfaceIndices[0], GL_STATIC_DRAW);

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

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->HudShader;

				ShaderProgram = shader->GetID();
				ViewMatrixLocation = shader->GetViewMatrixLocation();
				ProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
				ModelMatrixLocation = shader->GetModelMatrixLocation();
				NormalMatrixLocation = shader->GetNormalMatrixLocation();
				ModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
				ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

				glUseProgram(ShaderProgram);
				AngleLocation = glGetUniformLocation(ShaderProgram, "Angle");
				if (AngleLocation == -1) vml::os::Error("GlProgram : hud requires 'Angle' uniform, check shader source code");
				glUniform1i(glGetUniformLocation(ShaderProgram, "TextureSampler1"), 0);
				glUniform1i(glGetUniformLocation(ShaderProgram, "TextureSampler2"), 1);
				glUseProgram(0);

			}

			~HudRing()
			{
				if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
				if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
				if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
				if (Texture1) vml::TextureStore->UnLoad(Texture1->GetResourceFileName());
				if (Texture2) vml::TextureStore->UnLoad(Texture2->GetResourceFileName());
			}

	};

} // end of vml namespace


////////////////////////////////////////////////////////////////////////////////////

namespace fa2040
{

	/////////////////////////////////////////////////////////////////
	// mesh class

	class HudBar
	{
		private:

			GLuint					VAOid;					// vertex array object id
			GLuint					VertexBufferObject;		// vertex buffer object
			GLuint					IndexBufferObject;		// surface index buffer object
			GLuint					ShaderProgram;
			GLuint					ViewMatrixLocation;
			GLuint					ProjectionMatrixLocation;
			GLuint					ModelMatrixLocation;
			GLuint					NormalMatrixLocation;
			GLuint					ModelViewMatrixLocation;
			GLuint					ModelViewProjectionMatrixLocation;
			GLuint					BarLocation;
			glm::mat4				M, MV, MVP, V;
			glm::mat3				N;
			vml::textures::Texture *Texture1;
			vml::textures::Texture *Texture2;

		public:

			float					Bar;
			bool					Opaque;

			// ---------------------------------------------------------------
			//

			void DrawOrtho(const glm::vec3 &scale, const glm::vec3 &pos, vml::views::View *view)
			{

				if (view == nullptr)
					vml::os::Error("Null matrix cam for ortho rendering");

				float width = view->GetViewPortWidth();
				float height = view->GetViewPortHeight();

				float *m = glm::value_ptr(M);

				m[0] = scale.x;
				m[1] = 0;
				m[2] = 0;
				m[3] = 0;

				m[4] = 0;
				m[5] = -scale.y;
				m[6] = 0;
				m[7] = 0;

				m[8] = 0;
				m[9] = 0;
				m[10] = 1;
				m[11] = 0;

				m[12] = pos.x;
				m[13] = -pos.y + height;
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
				glUniform1f(BarLocation, Bar);

				// draw 

				glActiveTexture(GL_TEXTURE0);
				glBindTexture(GL_TEXTURE_2D, Texture1->GetID());
				glActiveTexture(GL_TEXTURE0 + 1);
				glBindTexture(GL_TEXTURE_2D, Texture2->GetID());

				glBindVertexArray(VAOid);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glDisable(GL_CULL_FACE);
				glEnable(GL_BLEND);
				glDisable(GL_DEPTH_TEST);

				if (!Opaque) glBlendFunc(GL_SRC_ALPHA, GL_ONE);
				else
					glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

				glDepthMask(GL_FALSE);

				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

				glDepthMask(GL_TRUE);
				glEnable(GL_DEPTH_TEST);
				glEnable(GL_CULL_FACE);
				glDisable(GL_BLEND);

				glBindTexture(GL_TEXTURE_2D, 0);
				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
			}

			// ---------------------------------------------------------------
			// constructors / destructors

			HudBar(const std::string &text1, const std::string &text2)
			{
				VAOid = 0;
				VertexBufferObject = 0;
				IndexBufferObject = 0;

				M = glm::mat4(1.0f);
				N = glm::mat3(1.0f);
				V = glm::mat4(1.0f);
				MV = glm::mat4(1.0f);
				MVP = glm::mat4(1.0f);
				Opaque=0;

				// vertices

				vml::meshes::Vertex3d	VertexArray[4];

				VertexArray[0].Pos[0]    = -0.5f;
				VertexArray[0].Pos[1]    =  0.5f;
				VertexArray[0].Pos[2]    =  0.0f;
				VertexArray[0].Pos[3]    =  1.0f;
				VertexArray[0].Normal[0] =  0.0f;
				VertexArray[0].Normal[1] =  0.0f;
				VertexArray[0].Normal[2] =  0.0f;
				VertexArray[0].Color[0]  =  0.0f;
				VertexArray[0].Color[1]  =  0.0f;
				VertexArray[0].Color[2]  =  0.0f;
				VertexArray[0].Color[3]  =  0.0f;
				VertexArray[0].UV[0]     =  0.0f;
				VertexArray[0].UV[1]     =  0.0f;

				VertexArray[1].Pos[0]    =  0.5f;
				VertexArray[1].Pos[1]    =  0.5f;
				VertexArray[1].Pos[2]    =  0.0f;
				VertexArray[1].Pos[3]    =  1.0f;
				VertexArray[1].Normal[0] =  0.0f;
				VertexArray[1].Normal[1] =  0.0f;
				VertexArray[1].Normal[2] =  0.0f;
				VertexArray[1].Color[0]  =  0.0f;
				VertexArray[1].Color[1]  =  0.0f;
				VertexArray[1].Color[2]  =  0.0f;
				VertexArray[1].Color[3]  =  0.0f;
				VertexArray[1].UV[0]     =  1.0f;
				VertexArray[1].UV[1]     =  0.0f;

				VertexArray[2].Pos[0]    =  0.5f;
				VertexArray[2].Pos[1]    = -0.5f;
				VertexArray[2].Pos[2]    =  0.0f;
				VertexArray[2].Pos[3]    =  1.0f;
				VertexArray[2].Normal[0] =  0.0f;
				VertexArray[2].Normal[1] =  0.0f;
				VertexArray[2].Normal[2] =  0.0f;
				VertexArray[2].Color[0]  =  0.0f;
				VertexArray[2].Color[1]  =  0.0f;
				VertexArray[2].Color[2]  =  0.0f;
				VertexArray[2].Color[3]  =  0.0f;
				VertexArray[2].UV[0]     =  1.0f;
				VertexArray[2].UV[1]     =  1.0f;

				VertexArray[3].Pos[0]    = -0.5f;
				VertexArray[3].Pos[1]    = -0.5f;
				VertexArray[3].Pos[2]    =  0.0f;
				VertexArray[3].Pos[3]    =  1.0f;
				VertexArray[3].Normal[0] =  0.0f;
				VertexArray[3].Normal[1] =  0.0f;
				VertexArray[3].Normal[2] =  0.0f;
				VertexArray[3].Color[0]  =  0.0f;
				VertexArray[3].Color[1]  =  0.0f;
				VertexArray[3].Color[2]  =  0.0f;
				VertexArray[3].Color[3]  =  0.0f;
				VertexArray[3].UV[0]     =  0.0f;
				VertexArray[3].UV[1]     =  1.0f;

				// indices

				GLuint SurfaceIndices[6];

				SurfaceIndices[0] = 2;
				SurfaceIndices[1] = 1;
				SurfaceIndices[2] = 0;
				SurfaceIndices[3] = 3;
				SurfaceIndices[4] = 2;
				SurfaceIndices[5] = 0;

				Bar = 0.0f;

				// load textures

				Texture1 = vml::TextureStore->Load(text1, nullptr);
				Texture2 = vml::TextureStore->Load(text2, nullptr);

				// Create the VAO

				glGenVertexArrays(1, &VAOid);
				glBindVertexArray(VAOid);

				// Create the Vertex Buffer Object 

				glGenBuffers(1, &VertexBufferObject);
				glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
				glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

				// Create the Index Buffer Object 

				glGenBuffers(1, &IndexBufferObject);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(GLuint), &SurfaceIndices[0], GL_STATIC_DRAW);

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

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->HorzHudShader;

				ShaderProgram = shader->GetID();
				ViewMatrixLocation = shader->GetViewMatrixLocation();
				ProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
				ModelMatrixLocation = shader->GetModelMatrixLocation();
				NormalMatrixLocation = shader->GetNormalMatrixLocation();
				ModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
				ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

				glUseProgram(ShaderProgram);
				BarLocation = glGetUniformLocation(ShaderProgram, "Bar");
				if (BarLocation == -1) vml::os::Error("GlProgram : hud requires 'Bar' uniform, check shader source code");
				glUniform1i(glGetUniformLocation(ShaderProgram, "TextureSampler1"), 0);
				glUniform1i(glGetUniformLocation(ShaderProgram, "TextureSampler2"), 1);
				glUseProgram(0);

			}

			~HudBar()
			{
				if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
				if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
				if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
				if (Texture1) vml::TextureStore->UnLoad(Texture1->GetResourceFileName());
				if (Texture2) vml::TextureStore->UnLoad(Texture2->GetResourceFileName());
			}

	};

} // end of vml namespace


///////////////////////////////////////////////////////////////////////////////////
// draw a textured quad

namespace fa2040
{

	/////////////////////////////////////////////////////////////////
	// mesh class

	class TexturedQuad2
	{
		private:

			GLuint					VAOid;					// vertex array object id
			GLuint					VertexBufferObject;		// vertex buffer object
			GLuint					IndexBufferObject;		// surface index buffer object
			GLuint					ShaderProgram;
			GLuint					ViewMatrixLocation;
			GLuint					ProjectionMatrixLocation;
			GLuint					ModelMatrixLocation;
			GLuint					NormalMatrixLocation;
			GLuint					ModelViewMatrixLocation;
			GLuint					ModelViewProjectionMatrixLocation;
			glm::mat4				M, MV, MVP, V;
			glm::mat3				N;
			vml::textures::Texture *Texture;

		public:

			bool				Opaque;
			float 				Angle;

			// ---------------------------------------------------------------
			//

			void DrawOrtho(const glm::vec3 &scale, const glm::vec3 &pos, vml::views::View *view)
			{

				if (view == nullptr)
					vml::os::Error("Null matrix cam for ortho rendering");

				float width = view->GetViewPortWidth();
				float height = view->GetViewPortHeight();

				float *m = glm::value_ptr(M);

				float sz = sin(Angle*vml::math::DEGTORAD);
				float cz = cos(Angle*vml::math::DEGTORAD);

				// compute model matrix
			
				m[ 0] =  cz*scale.x;
				m[ 1] =  sz*scale.x;
				m[ 2] =  0;
				m[ 3] =  0;
				m[ 4] = -sz*scale.y;
				m[ 5] =  cz*scale.y;
				m[ 6] =  0;
				m[ 7] =  0;
				m[ 8] =  0;
				m[ 9] =  0;
				m[10] =  1;
				m[11] =  0;
				m[12] =  pos.x;
				m[13] = -pos.y + height;
				m[14] =  0;
				m[15] =  1;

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
				glBindTexture(GL_TEXTURE_2D, Texture->GetID());
				glBindVertexArray(VAOid);
				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glDisable(GL_CULL_FACE);
				glEnable(GL_BLEND);
				glDisable(GL_DEPTH_TEST);

				if (!Opaque) glBlendFunc(GL_SRC_ALPHA, GL_ONE);
				else
					glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

				glDepthMask(GL_FALSE);
				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
				glDepthMask(GL_TRUE);
				glEnable(GL_DEPTH_TEST);
				glEnable(GL_CULL_FACE);
				glDisable(GL_BLEND);
				glBindTexture(GL_TEXTURE_2D, 0);
				glBindVertexArray(0);
				glUseProgram(0);

			}

			// ---------------------------------------------------------------
			// constructors / destructors

			TexturedQuad2(const std::string &text)
			{
				VAOid = 0;
				VertexBufferObject = 0;
				IndexBufferObject = 0;

				M = glm::mat4(1.0f);
				N = glm::mat3(1.0f);
				V = glm::mat4(1.0f);
				MV = glm::mat4(1.0f);
				MVP = glm::mat4(1.0f);
				Opaque=0;

				// vertices

				vml::meshes::Vertex3d	VertexArray[4];

				VertexArray[0].Pos[0] = -0.5f;
				VertexArray[0].Pos[1] = 0.5f;
				VertexArray[0].Pos[2] = 0.0f;
				VertexArray[0].Pos[3] = 1.0f;
				VertexArray[0].Normal[0] = 0.0f;
				VertexArray[0].Normal[1] = 0.0f;
				VertexArray[0].Normal[2] = 0.0f;
				VertexArray[0].Color[0] = 0.0f;
				VertexArray[0].Color[1] = 0.0f;
				VertexArray[0].Color[2] = 0.0f;
				VertexArray[0].Color[3] = 0.0f;
				VertexArray[0].UV[0] = 0.0f;
				VertexArray[0].UV[1] = 0.0f;

				VertexArray[1].Pos[0] = 0.5f;
				VertexArray[1].Pos[1] = 0.5f;
				VertexArray[1].Pos[2] = 0.0f;
				VertexArray[1].Pos[3] = 1.0f;
				VertexArray[1].Normal[0] = 0.0f;
				VertexArray[1].Normal[1] = 0.0f;
				VertexArray[1].Normal[2] = 0.0f;
				VertexArray[1].Color[0] = 0.0f;
				VertexArray[1].Color[1] = 0.0f;
				VertexArray[1].Color[2] = 0.0f;
				VertexArray[1].Color[3] = 0.0f;
				VertexArray[1].UV[0] = 1.0f;
				VertexArray[1].UV[1] = 0.0f;

				VertexArray[2].Pos[0] = 0.5f;
				VertexArray[2].Pos[1] = -0.5f;
				VertexArray[2].Pos[2] = 0.0f;
				VertexArray[2].Pos[3] = 1.0f;
				VertexArray[2].Normal[0] = 0.0f;
				VertexArray[2].Normal[1] = 0.0f;
				VertexArray[2].Normal[2] = 0.0f;
				VertexArray[2].Color[0] = 0.0f;
				VertexArray[2].Color[1] = 0.0f;
				VertexArray[2].Color[2] = 0.0f;
				VertexArray[2].Color[3] = 0.0f;
				VertexArray[2].UV[0] = 1.0f;
				VertexArray[2].UV[1] = 1.0f;

				VertexArray[3].Pos[0] = -0.5f;
				VertexArray[3].Pos[1] = -0.5f;
				VertexArray[3].Pos[2] = 0.0f;
				VertexArray[3].Pos[3] = 1.0f;
				VertexArray[3].Normal[0] = 0.0f;
				VertexArray[3].Normal[1] = 0.0f;
				VertexArray[3].Normal[2] = 0.0f;
				VertexArray[3].Color[0] = 0.0f;
				VertexArray[3].Color[1] = 0.0f;
				VertexArray[3].Color[2] = 0.0f;
				VertexArray[3].Color[3] = 0.0f;
				VertexArray[3].UV[0] = 0.0f;
				VertexArray[3].UV[1] = 1.0f;

				// indices

				GLuint SurfaceIndices[6];

				SurfaceIndices[0] = 2;
				SurfaceIndices[1] = 1;
				SurfaceIndices[2] = 0;
				SurfaceIndices[3] = 3;
				SurfaceIndices[4] = 2;
				SurfaceIndices[5] = 0;

				// load texture

				Texture = vml::TextureStore->Load(text, nullptr);

				// Create the VAO

				glGenVertexArrays(1, &VAOid);
				glBindVertexArray(VAOid);

				// Create the Vertex Buffer Object 

				glGenBuffers(1, &VertexBufferObject);
				glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
				glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

				// Create the Index Buffer Object 

				glGenBuffers(1, &IndexBufferObject);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(GLuint), &SurfaceIndices[0], GL_STATIC_DRAW);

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

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->TextureShaderAlpha;

				ShaderProgram = shader->GetID();
				ViewMatrixLocation = shader->GetViewMatrixLocation();
				ProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
				ModelMatrixLocation = shader->GetModelMatrixLocation();
				NormalMatrixLocation = shader->GetNormalMatrixLocation();
				ModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
				ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

			}

			~TexturedQuad2()
			{
				if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
				if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
				if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
				if (Texture) vml::TextureStore->UnLoad(Texture->GetResourceFileName());
			}

	};

} // end of vml namespace


///////////////////////////////////////////////////////////////////////////////////
// draw a textured quad

namespace fa2040
{

	/////////////////////////////////////////////////////////////////
	// mesh class

	class LevelMap2
	{
		private:

			GLuint							   VAOid;					// vertex array object id
			GLuint							   VertexBufferObject;		// vertex buffer object
			GLuint							   IndexBufferObject;		// surface index buffer object
			GLuint							   ShaderProgram;
			GLuint							   ViewMatrixLocation;
			GLuint							   ProjectionMatrixLocation;
			GLuint							   ModelMatrixLocation;
			GLuint							   NormalMatrixLocation;
			GLuint							   ModelViewMatrixLocation;
			GLuint							   ModelViewProjectionMatrixLocation;

			GLuint							   RadiusLocation;
			GLuint							   TxLocation;
			GLuint							   TyLocation;
			GLuint							   ALocation;
			GLuint							   BLocation;

			glm::mat4						   M, MV, MVP, V;
			glm::mat3						   N;
			vml::textures::Texture			  *Texture;

			int								   Vertices;
			int								   Indices;
			std::vector<vml::meshes::Vertex3d> VertexArray;
			std::vector<GLuint>				   SurfaceIndices;
			int								   Width;
			int								   Height;

		public:

			bool Opaque;
			float Radius;
			float A;
			float B;
			float Tx;
			float Ty;
			glm::vec3 Pos;
			glm::vec3 MapDim;
			float Scale;

			// ---------------------------------------------------------------

			int GetWidth() const
			{
				return Width;
			}
			
			int GetHeight() const
			{
				return Height;
			}
			
			// ---------------------------------------------------------------
			//

			void DrawOrtho(const glm::vec3 &scale, const glm::vec3 &pos, vml::views::View *view)
			{

				if (view == nullptr)
					vml::os::Error("Null matrix cam for ortho rendering");

				float width = view->GetViewPortWidth();
				float height = view->GetViewPortHeight();

				float *m = glm::value_ptr(M);

				m[0] = scale.x;
				m[1] = 0;
				m[2] = 0;
				m[3] = 0;

				m[4] = 0;
				m[5] = -scale.y;
				m[6] = 0;
				m[7] = 0;

				m[8] = 0;
				m[9] = 0;
				m[10] = 1;
				m[11] = 0;

				m[12] = pos.x;
				m[13] = -pos.y + height;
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

				glUniform1f(RadiusLocation, Radius);
				glUniform1f(TxLocation, Tx);
				glUniform1f(TyLocation, Ty);
				glUniform1f(ALocation, A);
				glUniform1f(BLocation, B);

				glActiveTexture(GL_TEXTURE0);
				glBindTexture(GL_TEXTURE_2D, Texture->GetID());
				glBindVertexArray(VAOid);
				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glDisable(GL_CULL_FACE);
				glEnable(GL_BLEND);
				glDisable(GL_DEPTH_TEST);

				if (!Opaque) glBlendFunc(GL_SRC_ALPHA, GL_ONE);
				else
					glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

				glDepthMask(GL_FALSE);
				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
				glDepthMask(GL_TRUE);
				glEnable(GL_DEPTH_TEST);
				glEnable(GL_CULL_FACE);
				glDisable(GL_BLEND);
				glBindTexture(GL_TEXTURE_2D, 0);
				glBindVertexArray(0);
				glUseProgram(0);

			}

			// ---------------------------------------------------------------
			// constructors / destructors

			LevelMap2(const std::string &text)
			{
				VAOid = 0;
				VertexBufferObject = 0;
				IndexBufferObject = 0;

				M   = glm::mat4(1.0f);
				N   = glm::mat3(1.0f);
				V   = glm::mat4(1.0f);
				MV  = glm::mat4(1.0f);
				MVP = glm::mat4(1.0f);
				Opaque = 0;

				Radius		= 0.5f;
				A			= 1;
				B			= 1;
				Tx			= 0.5f;
				Ty			= 0.5f;
				Pos			= glm::vec3(0,0,0);
				MapDim.x	= 0;
				MapDim.y    = 0;
				Width		= 0;
				Height		= 0;
				Scale		= 1;

				// vertices

				vml::meshes::Vertex3d v;

				v.Pos[0]    = -0.5;
				v.Pos[1]    =  0.5;
				v.Pos[2]    = 0;
				v.Pos[3]    = 1;
				v.Normal[0] = 0;
				v.Normal[1] = 0;
				v.Normal[2] = 0;
				v.Color[0] = 0;
				v.Color[1] = 0;
				v.Color[2] = 0;
				v.Color[3] = 0;
				v.UV[0] = 0;
				v.UV[1] = 0;

				VertexArray.emplace_back(v);

				v.Pos[0]    = 0.5;
				v.Pos[1]    = 0.5;
				v.Pos[2]    = 0;
				v.Pos[3]    = 1;
				v.Normal[0] = 0;
				v.Normal[1] = 0;
				v.Normal[2] = 0;
				v.Color[0]  = 0;
				v.Color[1]  = 0;
				v.Color[2]  = 0;
				v.Color[3]  = 0;
				v.UV[0]     = 1;
				v.UV[1]     = 0;

				VertexArray.emplace_back(v);

				v.Pos[0]    =  0.5;
				v.Pos[1]    = -0.5;
				v.Pos[2]    = 0;
				v.Pos[3]    = 1;
				v.Normal[0] = 0;
				v.Normal[1] = 0;
				v.Normal[2] = 0;
				v.Color[0]  = 0;
				v.Color[1]  = 0;
				v.Color[2]  = 0;
				v.Color[3]  = 0;
				v.UV[0]     = 1;
				v.UV[1]     = 1;

				VertexArray.emplace_back(v);

				v.Pos[0]    = -0.5;
				v.Pos[1]    = -0.5;
				v.Pos[2]    = 0;
				v.Pos[3]    = 1;
				v.Normal[0] = 0;
				v.Normal[1] = 0;
				v.Normal[2] = 0;
				v.Color[0]  = 0;
				v.Color[1]  = 0;
				v.Color[2]  = 0;
				v.Color[3]  = 0;
				v.UV[0]     = 0;
				v.UV[1]     = 1;

				VertexArray.emplace_back(v);

				Vertices = VertexArray.size();

				// indices

				SurfaceIndices.emplace_back(2);
				SurfaceIndices.emplace_back(1);
				SurfaceIndices.emplace_back(0);
				SurfaceIndices.emplace_back(3);
				SurfaceIndices.emplace_back(2);
				SurfaceIndices.emplace_back(0);

				Indices = SurfaceIndices.size();

				// load texture

				Texture = vml::TextureStore->Load(text, nullptr);

				Width=Texture->GetWidth();
				Height = Texture->GetHeight();

				A = 1;
				B = (float)(Height)/(float)(Width);

				MapDim.x = Texture->GetWidth();
				MapDim.y = Texture->GetHeight();

				// Create the VAO

				glGenVertexArrays(1, &VAOid);
				glBindVertexArray(VAOid);

				// Create the Vertex Buffer Object 

				glGenBuffers(1, &VertexBufferObject);
				glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
				glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

				// Create the Index Buffer Object 

				glGenBuffers(1, &IndexBufferObject);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(GLuint), &SurfaceIndices[0], GL_STATIC_DRAW);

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

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->TextureShaderAlphaLevelMap;

				ShaderProgram = shader->GetID();
				ViewMatrixLocation = shader->GetViewMatrixLocation();
				ProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
				ModelMatrixLocation = shader->GetModelMatrixLocation();
				NormalMatrixLocation = shader->GetNormalMatrixLocation();
				ModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
				ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

				RadiusLocation = glGetUniformLocation(ShaderProgram, "Radius");
				if (RadiusLocation == -1) vml::os::Error("GlProgram : cannot find 'A' uniform, check shader source code");
				TxLocation = glGetUniformLocation(ShaderProgram, "Tx");
				if (TxLocation == -1) vml::os::Error("GlProgram : cannot find 'Tx' uniform, check shader source code");
				TyLocation = glGetUniformLocation(ShaderProgram, "Ty");
				if (TyLocation == -1) vml::os::Error("GlProgram : cannot find 'Ty' uniform, check shader source code");
				ALocation = glGetUniformLocation(ShaderProgram, "A");
				if (ALocation == -1) vml::os::Error("GlProgram : cannot find 'A' uniform, check shader source code");
				BLocation = glGetUniformLocation(ShaderProgram, "B");
				if (BLocation == -1) vml::os::Error("GlProgram : cannot find 'B' uniform, check shader source code");

			}

			~LevelMap2()
			{
				if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
				if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
				if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
				if (Texture) vml::TextureStore->UnLoad(Texture->GetResourceFileName());
			}

	};

} // end of vml namespace

///////////////////////////////////////////////////////////////////////////////////
// draw a textured quad

namespace fa2040
{

	class CleoGui
	{

		private:

			vml::fonts::GlFont	  *Font;
			vml::fonts::GlFont	  *MediumFont;
			fa2040::HudRing		  *HudRing1;
			fa2040::HudBar		  *HudBar;
			fa2040::TexturedQuad2 *OuterRing;
			fa2040::TexturedQuad2 *ScoreBar;
			fa2040::TexturedQuad2 *Triangle;
			fa2040::TexturedQuad2 *RepHubs;
			fa2040::TexturedQuad2 *Scientist;
			std::string			   FuelDisplayText;
			std::string			   ScoreDisplayText;
			std::string			   PilotsDisplayText;
			std::string			   CaptivesDisplayText;
			std::string			   RoundsDisplayText;
			std::string			   MissilesDisplayText;
			std::string			   DamageDisplayText;
			int					   ViewPortWidth;
			int					   ViewPortHeight;
			bool				   Opaque;

			glm::vec3   FuelDisplayPos;
			glm::vec3   FuelDisplayPosRatio;
			float       FuelLevel;

			glm::vec3   LeftDisplayPos;
			glm::vec3   LeftDisplayPosRatio;

			glm::vec3   RightPanelPos;
			glm::vec3   RightPanelPosRatio;

		public:

			glm::vec3   MapDisplayPos;
			glm::vec3   MapDisplayPosRatio;
			glm::vec3   DamageDisplayScaling;
			float       DamageLevel;
			
			float	    Score;
			float		ScoreMax;
			float		ScoreStep;
			float		ScoreLimitMin;
			float		ScoreLimitMax;

			float	    Pilots;
			float		PilotsMax;
			float		PilotsStep;
			float		PilotsLimitMin;
			float		PilotsLimitMax;

			float	    Captives;
			float		CaptivesMax;
			float		CaptivesStep;
			float		CaptivesLimitMin;
			float		CaptivesLimitMax;


			float	    Rounds;
			float		RoundsMax;
			float		RoundsStep;
			float		RoundsLimitMin;
			float		RoundsLimitMax;

			float	    Missiles;
			float		MissilesMax;
			float		MissilesStep;
			float		MissilesLimitMin;
			float		MissilesLimitMax;

			float	    Damage;
			float		DamageMax;
			float		DamageStep;
			float		DamageLimitMin;
			float		DamageLimitMax;

		public:

			fa2040::LevelMap2  *LevelMap;

			// ------------------------------------------------------------------------------------

			void FuelDisplay(vml::views::View *view)
			{

				FuelDisplayPos = glm::vec3(ViewPortWidth*0.08f, ViewPortHeight*0.12f, 0);
								
				float level = floor(FuelLevel);

				if (level == 100.0f)
				{
					FuelDisplayText = vml::strings::StringConverter::FromFloatToString(level) + "%";
					Font->Draw(FuelDisplayText, glm::vec2(FuelDisplayPos.x - 40, FuelDisplayPos.y - 40), vml::colors::White, view);
				}

				if (level < 100.0f && level >= 10.0f)
				{
					FuelDisplayText = vml::strings::StringConverter::FromFloatToString(level) + "%";
					Font->Draw(FuelDisplayText, glm::vec2(FuelDisplayPos.x - 35, FuelDisplayPos.y - 40), vml::colors::White, view);
				}

				if (level < 10.0f && level >= 0.0f)
				{
					FuelDisplayText = vml::strings::StringConverter::FromFloatToString(level) + "%";
					Font->Draw(FuelDisplayText, glm::vec2(FuelDisplayPos.x - 20, FuelDisplayPos.y - 40), vml::colors::White, view);
				}

				MediumFont->Draw("FUEL", glm::vec2(FuelDisplayPos.x - 25, FuelDisplayPos.y + 10), vml::colors::White, view);
				OuterRing->DrawOrtho(glm::vec3(200, 200, 1), FuelDisplayPos, view);
				HudRing1->DrawOrtho(glm::vec3(200, 200, 1) * glm::vec3(0.95f, 0.95f, 1), FuelDisplayPos + glm::vec3(1, -3.5f, 0), view);
			}

			// ------------------------------------------------------------------------------------

			void LeftPanel(vml::views::View *view)
			{
				glm::vec3 T0, T1;
				glm::vec3 S0;

				ScoreDisplayText = vml::strings::StringConverter::FromFloatToString(floor(ScoreStep)) + " / " + vml::strings::StringConverter::FromFloatToString(ScoreMax);
				PilotsDisplayText = vml::strings::StringConverter::FromFloatToString(floor(PilotsStep)) + " / " + vml::strings::StringConverter::FromFloatToString(PilotsMax);
				CaptivesDisplayText = vml::strings::StringConverter::FromFloatToString(floor(CaptivesStep)) + " / " + vml::strings::StringConverter::FromFloatToString(CaptivesMax);

				LeftDisplayPos = glm::vec3(ViewPortWidth*LeftDisplayPosRatio.x, ViewPortHeight*LeftDisplayPosRatio.y, 0);
				
				T0 = LeftDisplayPos;
				S0 = glm::vec3(512, -32, 1);
				ScoreBar->DrawOrtho(S0, T0, view);
				T1 = glm::vec3(T0.x - 150, T0.y - 45, 0);
				MediumFont->Draw("SCORE", glm::vec2(T1.x, T1.y), vml::colors::White, view);
				MediumFont->Draw(ScoreDisplayText, glm::vec2(T1.x + 220, T1.y), vml::colors::White, view);
				HudBar->Bar = Score;
				HudBar->DrawOrtho(glm::vec3(512, -128, 1), glm::vec3(T0.x -0.5, T0.y + 1, 0), view);

				float ty = 60;

				T0 = LeftDisplayPos + glm::vec3(0, ty, 0);
				S0 = glm::vec3(512, -32, 1);
				ScoreBar->DrawOrtho(S0, T0, view);
				T1 = glm::vec3(T0.x - 150, T0.y - 45, 0);
				MediumFont->Draw("PILOTS LEFT", glm::vec2(T1.x, T1.y), vml::colors::White, view);
				MediumFont->Draw(PilotsDisplayText, glm::vec2(T1.x + 220, T1.y), vml::colors::White, view);
				HudBar->Bar = Pilots;
				HudBar->DrawOrtho(glm::vec3(512, -128, 1), glm::vec3(T0.x -0.5, T0.y + 1, 0), view);

				ty += 60;

				T0 = LeftDisplayPos + glm::vec3(0, ty, 0);
				S0 = glm::vec3(512, -32, 1);
				ScoreBar->DrawOrtho(S0, T0, view);
				T1 = glm::vec3(T0.x - 150, T0.y - 45, 0);
				MediumFont->Draw("CAPTIVES LEFT", glm::vec2(T1.x, T1.y), vml::colors::White, view);
				MediumFont->Draw(CaptivesDisplayText, glm::vec2(T1.x + 220, T1.y), vml::colors::White, view);
				HudBar->Bar = Captives;
				HudBar->DrawOrtho(glm::vec3(512, -128, 1), glm::vec3(T0.x - 0.5, T0.y + 1, 0), view);

			}

			void RightPanel(vml::views::View *view)
			{

				glm::vec3 T0, T1;
				glm::vec3 S0;

				RoundsDisplayText = vml::strings::StringConverter::FromFloatToString(floor(RoundsStep)) + " / " + vml::strings::StringConverter::FromFloatToString(RoundsMax);
				MissilesDisplayText = vml::strings::StringConverter::FromFloatToString(floor(MissilesStep)) + " / " + vml::strings::StringConverter::FromFloatToString(MissilesMax);
				DamageDisplayText = vml::strings::StringConverter::FromIntToString(Damage) + " %";

				RightPanelPos = glm::vec3(ViewPortWidth*RightPanelPosRatio.x, ViewPortHeight*RightPanelPosRatio.y, 0);

				T0 = RightPanelPos;
				S0 = glm::vec3(512, -32, 1);
				ScoreBar->DrawOrtho(S0, T0, view);
				T1 = glm::vec3(T0.x - 150, T0.y - 45, 0);
				MediumFont->Draw("ROUNDS", glm::vec2(T1.x, T1.y), vml::colors::White, view);
				MediumFont->Draw(RoundsDisplayText, glm::vec2(T1.x + 200, T1.y), vml::colors::White, view);
				HudBar->Bar= Rounds;
				HudBar->DrawOrtho(glm::vec3(512, -128, 1), glm::vec3(T0.x - 0.5, T0.y + 1, 0), view);

				float ty = 60;

				T0 = RightPanelPos + glm::vec3(0, ty, 0);
				S0 = glm::vec3(512, -32, 1);
				ScoreBar->DrawOrtho(S0, T0, view);
				T1 = glm::vec3(T0.x - 150, T0.y - 45, 0);
				MediumFont->Draw("MISSILES", glm::vec2(T1.x, T1.y), vml::colors::White, view);
				MediumFont->Draw(MissilesDisplayText, glm::vec2(T1.x + 200, T1.y), vml::colors::White, view);
				HudBar->Bar = Missiles;
				HudBar->DrawOrtho(glm::vec3(512, -128, 1), glm::vec3(T0.x - 0.5, T0.y + 1, 0), view);

				ty += 60;
				
				T0 = RightPanelPos + glm::vec3(0, ty, 0);
				S0 = glm::vec3(512, -32, 1);
				ScoreBar->DrawOrtho(S0, T0, view);
				T1 = glm::vec3(T0.x - 150, T0.y - 45, 0);
				MediumFont->Draw("DAMAGE", glm::vec2(T1.x, T1.y), vml::colors::White, view);
				MediumFont->Draw(DamageDisplayText, glm::vec2(T1.x + 200, T1.y), vml::colors::White, view);
				HudBar->Bar = Damage;
				HudBar->DrawOrtho(glm::vec3(512, -128, 1), glm::vec3(T0.x - 0.5, T0.y + 1, 0), view);
				
			}

			void ScaleMap(float ts)
			{
				LevelMap->Scale *= ts;
			}

			void UnScaleMap(float ts)
			{
				LevelMap->Scale /= ts;
			}

			void MapFrame(vml::views::View *view, const glm::vec3 &pos, const glm::vec3 &dir, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				float F = LevelMap->Scale;

				// map copter position to level map 

				LevelMap->Tx    =     (pos.x - bmin.x) / (bmax.x - bmin.x);
				LevelMap->Ty    = 1 - (pos.y - bmin.y) / (bmax.y - bmin.y);
				
				// compute direction angle

				Triangle->Angle = atan2(dir.y, dir.x)*vml::math::RADTODEG + 90;

				// scroll map accordingly to mapped copter pos 

				LevelMap->Radius    =  0.62 / F;
				LevelMap->MapDim.x  =  LevelMap->GetWidth()*F;
				LevelMap->MapDim.y  = -LevelMap->GetHeight()*F;
				MapDisplayPos.x     =  ViewPortWidth*MapDisplayPosRatio.x;
				MapDisplayPos.y     =  ViewPortHeight*MapDisplayPosRatio.y;
				LevelMap->Pos.x		=  LevelMap->MapDim.x * ( -LevelMap->Tx + 0.5 );
				LevelMap->Pos.y		=  LevelMap->MapDim.y * (  LevelMap->Ty - 0.5 );

				// draw ring and map level texturemap

				OuterRing->DrawOrtho(DamageDisplayScaling, MapDisplayPos, view);
				LevelMap->DrawOrtho(LevelMap->MapDim, MapDisplayPos + LevelMap->Pos, view);
				Triangle->DrawOrtho(glm::vec3(14 * LevelMap->Scale, 14 * LevelMap->Scale, 1), MapDisplayPos, view);

//				glm::vec3 p0, p1, p2, p3;

//				p0 = MapDisplayPos + LevelMap->Pos + glm::vec3(-LevelMap->MapDim.x*0.5f, -LevelMap->MapDim.y*0.5f, 0);
//				p1 = MapDisplayPos + LevelMap->Pos + glm::vec3( LevelMap->MapDim.x*0.5f, -LevelMap->MapDim.y*0.5f, 0);
//				p2 = MapDisplayPos + LevelMap->Pos + glm::vec3( LevelMap->MapDim.x*0.5f,  LevelMap->MapDim.y*0.5f, 0);
//				p3 = MapDisplayPos + LevelMap->Pos + glm::vec3(-LevelMap->MapDim.x*0.5f,  LevelMap->MapDim.y*0.5f, 0);

//				Triangle->DrawOrtho(glm::vec3(14, 14, 1), p0, view);
//				Triangle->DrawOrtho(glm::vec3(14, 14, 1), p1, view);
//				Triangle->DrawOrtho(glm::vec3(14, 14, 1), p2, view);
//				Triangle->DrawOrtho(glm::vec3(14, 14, 1), p3, view);

				/*
				float F = LevelMap->Scale;
				LevelMap->Radius = 0.62 / F;
				LevelMap->MapWidth = LevelMap->GetWidth()*F;
				LevelMap->MapHeight = -LevelMap->GetHeight()*F;
				LevelMap->Tx = U;
				LevelMap->Ty = V;
				LevelMap->PosX = -U * LevelMap->MapWidth + LevelMap->MapWidth*0.5;
				LevelMap->PosY =  V * LevelMap->MapHeight - LevelMap->MapHeight*0.5f;
				glm::vec3 s = glm::vec3(LevelMap->MapWidth, LevelMap->MapHeight, 1);
				glm::vec3 p = glm::vec3(ViewPortWidth*0.5f + LevelMap->PosX, 180 + LevelMap->PosY, 0);
				glm::vec3 q = glm::vec3(ViewPortWidth*0.5f-0.4, 180+0.6, 0);
				OuterRing->DrawOrtho(FuelDisplayScaling, q, view);
				LevelMap->DrawOrtho(s,p, view);
				*/
			}
			
			void Draw(vml::views::View *view, const glm::vec3 &pos, const glm::vec3 &dir, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				ViewPortWidth = view->GetViewPortWidth();
				ViewPortHeight = view->GetViewPortHeight();
				FuelDisplay(view);
				LeftPanel(view);
				RightPanel(view);
				MapFrame(view,pos,dir,bmin,bmax);
			}

			// -------------------------------------------------------------------

			void IncFuel()
			{
				HudRing1->IncAngle();
				FuelLevel = 100.0f - HudRing1->GetAngle() * 100.0f / vml::math::PIMUL2;
			}

			void DecFuel()
			{
				HudRing1->DecAngle();
				FuelLevel = 100.0f - HudRing1->GetAngle() * 100.0f / vml::math::PIMUL2;
			}

			void IncScore()
			{
				ScoreStep += 1.0f;
				if (ScoreStep > ScoreMax)ScoreStep = ScoreMax;
				Score = 2*ScoreLimitMin + (ScoreStep)*(ScoreLimitMax - ScoreLimitMin) / (ScoreMax);
			}

			void DecScore()
			{
				ScoreStep -= 1.0f;
				if (ScoreStep < 0) ScoreStep= 0;
				Score = 2*ScoreLimitMin + (ScoreStep)*(ScoreLimitMax - ScoreLimitMin) / (ScoreMax);
			}

			void IncPilots()
			{
				PilotsStep += 1.0f;
				if (PilotsStep > PilotsMax)PilotsStep = PilotsMax;
				Pilots = 2*PilotsLimitMin + (PilotsStep)*(PilotsLimitMax - PilotsLimitMin) / (PilotsMax);
			}

			void DecPilots()
			{
				PilotsStep -= 1.0f;
				if (PilotsStep < 0) PilotsStep = 0;
				Pilots = 2*PilotsLimitMin + (PilotsStep)*(PilotsLimitMax - PilotsLimitMin) / (PilotsMax);
			}

			void IncCaptives()
			{
				CaptivesStep += 1.0f;
				if (CaptivesStep > CaptivesMax)CaptivesStep = CaptivesMax;
				Captives = 2*CaptivesLimitMin + (CaptivesStep)*(CaptivesLimitMax - CaptivesLimitMin) / (CaptivesMax);
			}

			void DecCaptives()
			{
				CaptivesStep -= 1.0f;
				if (CaptivesStep < 0) CaptivesStep = 0;
				Captives = 2*CaptivesLimitMin + (CaptivesStep)*(CaptivesLimitMax - CaptivesLimitMin) / (CaptivesMax);
			}

			void IncRounds()
			{
				RoundsStep += 1.0f;
				if (RoundsStep > RoundsMax)RoundsStep = RoundsMax;
				Rounds = 2*RoundsLimitMin + (RoundsStep)*(RoundsLimitMax - RoundsLimitMin) / (RoundsMax);
			}

			void DecRounds()
			{
				RoundsStep -= 1.0f;
				if (RoundsStep < 0) RoundsStep = 0;
				Rounds = 2*RoundsLimitMin + (RoundsStep)*(RoundsLimitMax - RoundsLimitMin) / (RoundsMax);
			}

			void IncMissiles()
			{
				MissilesStep += 1.0f;
				if (MissilesStep > MissilesMax)MissilesStep = MissilesMax;
				Missiles = 2*MissilesLimitMin + (MissilesStep)*(MissilesLimitMax - MissilesLimitMin) / (MissilesMax);
			}

			void DecMissiles()
			{
				MissilesStep -= 1.0f;
				if (MissilesStep < 0) MissilesStep = 0;
				Missiles = 2*MissilesLimitMin + (MissilesStep)*(MissilesLimitMax - MissilesLimitMin) / (MissilesMax);
			}

			void IncDamage()
			{
				DamageStep += 1.0f;
				if (DamageStep > DamageMax)DamageStep = DamageMax;
				Damage = 2* DamageLimitMin + (DamageStep)*(DamageLimitMax - DamageLimitMin) / (DamageMax);
			}

			void DecDamage()
			{
				DamageStep -= 1.0f;
				if (DamageStep < 0) DamageStep = 0;
				Damage = 2* DamageLimitMin + (DamageStep)*(DamageLimitMax - DamageLimitMin) / (DamageMax);
			}

			void SetOpaque(bool val)
			{
				HudRing1->Opaque  = val;
				HudBar->Opaque    = val; 
				OuterRing->Opaque = val;
				ScoreBar->Opaque  = val;
				LevelMap->Opaque  = val;
			}

			void PlaceRepHub(vml::views::View *view,const glm::vec3 &pos, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				float tx = -0.5f + (pos.x - bmin.x) / (bmax.x - bmin.x);
				float ty = -0.5f + (pos.y - bmin.y) / (bmax.y - bmin.y);

				glm::vec3 p(MapDisplayPos.x + LevelMap->Pos.x + tx * LevelMap->MapDim.x,
							MapDisplayPos.y + LevelMap->Pos.y + ty * LevelMap->MapDim.y,
							0);

				glm::vec3 d = MapDisplayPos - p;

				if (d.x*d.x + d.y*d.y < 74 * 74)
					RepHubs->DrawOrtho(glm::vec3(20 * LevelMap->Scale, 20 * LevelMap->Scale, 1),p,view);
			}

			void PlaceScientist(vml::views::View *view, const glm::vec3 &pos, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				float tx = -0.5f + (pos.x - bmin.x) / (bmax.x - bmin.x);
				float ty = -0.5f + (pos.y - bmin.y) / (bmax.y - bmin.y);
				
				glm::vec3 p(MapDisplayPos.x + LevelMap->Pos.x + tx * LevelMap->MapDim.x,
							MapDisplayPos.y + LevelMap->Pos.y - 12 * LevelMap->Scale + ty * LevelMap->MapDim.y,
							0);
				
				glm::vec3 d = MapDisplayPos - p;
				
				if (d.x*d.x + d.y*d.y <80*80)
					Scientist->DrawOrtho(glm::vec3(8 * LevelMap->Scale, 16 * LevelMap->Scale, 1),p,view);
					
			}

			// ---------------------------------------------------------------
			// constructors / destructors

			CleoGui()
			{
				Font       = vml::FontStore->Load("laser1.ttf", 35);
				MediumFont = vml::FontStore->Load("laser.ttf", 20);
				HudRing1   = new fa2040::HudRing("fa2040\\cleocopter\\hud_green_4_on.png", "fa2040\\cleocopter\\hud_green_6_off.png");
				HudBar     = new fa2040::HudBar("fa2040\\cleocopter\\leftpanelon17.png", "fa2040\\cleocopter\\leftpaneloff9.png");
				OuterRing  = new fa2040::TexturedQuad2("fa2040\\cleocopter\\hud_ring_512_0.png");
				ScoreBar   = new fa2040::TexturedQuad2("fa2040\\cleocopter\\rulerbar2.png");
				LevelMap   = new fa2040::LevelMap2("fa2040\\radar\\radar9.png");
				Triangle   = new fa2040::TexturedQuad2("fa2040\\radar\\arrow2.png");
				RepHubs    = new fa2040::TexturedQuad2("fa2040\\radar\\rep.png");
				Scientist  = new fa2040::TexturedQuad2("fa2040\\radar\\scientist.png");

				FuelDisplayPos		= glm::vec3(0, 0, 0);
				FuelDisplayPosRatio = glm::vec3(0.08f, 0.12f, 0);
				FuelLevel			= 100.0f;

				MapDisplayPos		  = glm::vec3(0, 0, 0);
				MapDisplayPosRatio	  = glm::vec3(0.911f, 0.12f, 0);
				DamageDisplayScaling  = glm::vec3(200, 200, 1);
				DamageLevel			  = 0.0f;

				LeftDisplayPos	     = glm::vec3(0, 0, 0);
				LeftDisplayPosRatio  = glm::vec3(0.13f, 0.84f, 0);

				ScoreMax         = 100.0f;
				ScoreStep        = 0.0f;
				ScoreLimitMin    = 0.09f;
				ScoreLimitMax    = 0.77f;
				Score		     = 2 * ScoreLimitMin + (ScoreStep)*(ScoreLimitMax - ScoreLimitMin) / (ScoreMax);

				PilotsMax        = 6.0f;
				PilotsStep       = 6.0f;
				PilotsLimitMin   = 0.09f;
				PilotsLimitMax   = 0.77f;
				Pilots		     = 2 * PilotsLimitMin + (PilotsStep)*(PilotsLimitMax - PilotsLimitMin) / (PilotsMax);

				CaptivesMax      = 32.0f;
				CaptivesStep     = 0.0f;
				CaptivesLimitMin = 0.09f;
				CaptivesLimitMax = 0.77f;
				Captives		 = 2 * CaptivesLimitMin + (CaptivesStep)*(CaptivesLimitMax - CaptivesLimitMin) / (CaptivesMax);

				RightPanelPos	   = glm::vec3(0, 0, 0);
				RightPanelPosRatio = glm::vec3(0.86f, 0.84f, 0);

				RoundsMax        = 1000.0f;
				RoundsStep       = 1000.0f;
				RoundsLimitMin   = 0.09f;
				RoundsLimitMax   = 0.77f;
				Rounds		     = 2 * RoundsLimitMin + (RoundsStep)*(RoundsLimitMax - RoundsLimitMin) / (RoundsMax);

				MissilesMax      = 16.0f;
				MissilesStep     = 16.0f;
				MissilesLimitMin = 0.09;
				MissilesLimitMax = 0.77f;
				Missiles		 = 2 * MissilesLimitMin + (MissilesStep)*(MissilesLimitMax - MissilesLimitMin) / (MissilesMax);

				DamageMax        = 100.0f;
				DamageStep       = 1.0f;
				DamageLimitMin   = 0.09f;
				DamageLimitMax	 = 0.77f;
				Damage			 = 2 * DamageLimitMin + (DamageStep)*(DamageLimitMax - DamageLimitMin) / (DamageMax);

				ViewPortWidth	 = 0;
				ViewPortHeight	 = 0;

				HudRing1->SetAngleStep(1);

				LevelMap->Scale = 1;
				Opaque			= 0;
			}

			~CleoGui()
			{
				if (HudBar)    delete HudBar;
				if (HudRing1)  delete HudRing1;
				if (OuterRing) delete OuterRing;
				if (ScoreBar)  delete ScoreBar;
				if (LevelMap)  delete LevelMap;
				if (Triangle)  delete Triangle;
				if( RepHubs)   delete RepHubs;
				if (Scientist) delete Scientist;
			}

	};

}
