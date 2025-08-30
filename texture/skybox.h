#pragma once


namespace vml
{
	namespace skyboxes
	{
		/////////////////////////////////////////////////////////////////////////////
		// simple skybox class

		class SkyBox : public vml::Asset
		{
			private:
				
				//----------------------------------------------------------------
				// private data

				unsigned int				   VAO;
				unsigned int				   VBO;
				unsigned int				   TextureId;
				vml::shaders::GlShaderProgram *Shader;

				//----------------------------------------------------------------
				// loads a cubemap texture from 6 individual texture faces order:
				// +X (right)
				// -X (left)
				// +Y (top)
				// -Y (bottom)
				// +Z (front) 
				// -Z (back)

				void LoadCubemap(std::vector<std::string> faces)
				{
					glGenTextures(1, &TextureId);
					glBindTexture(GL_TEXTURE_CUBE_MAP, TextureId);

					int width, height, nrChannels;

					for (unsigned int i = 0; i < faces.size(); i++)
					{

						std::string textfilename = vml::strings::StringUtils::TrimAndLower(faces[i]);

						unsigned char *data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);

						if (data)
							glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
						else
							vml::os::Error("Cubemap texture failed to load at path: %s", textfilename.c_str());

						stbi_image_free(data);

					}

					// set texture parameters

					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

				}

			public:

				//---------------------------------------------------------------

				void Draw(vml::views::View *view)
				{

					// setup shader

					Shader->Use();
					Shader->SetMat4Uniform("view", glm::mat4(glm::mat3(view->GetView())));			// remove translation from the view matrix
					Shader->SetMat4Uniform("projection", view->GetProjection());
					Shader->SetIntUniform("sampler", 0);

					// change depth function so depth test passes when values are equal to depth buffer's content

					glDepthFunc(GL_LEQUAL);

					// bind vao

					glBindVertexArray(VAO);
					glActiveTexture(GL_TEXTURE0);
					glBindTexture(GL_TEXTURE_CUBE_MAP, TextureId);
					glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

					glDrawArrays(GL_TRIANGLES, 0, 36);

					glBindVertexArray(0);
					glBindBuffer(GL_ARRAY_BUFFER, 0);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
					glUseProgram(0);

					// set depth function back to default

					glDepthFunc(GL_LESS);

				}

				//----------------------------------------------------------

				const GLuint GetID() const { return TextureId; }

				//----------------------------------------------------------
				// ctor / dtor

				SkyBox(const std::string &resourcefilename, void *args=nullptr) : vml::Asset(resourcefilename,"SkyBox",args)
				{
					// cleans everything and uses raii paradigm to load cubemap resource

					Shader=vml::ShaderStore->Load("skybox\\skybox.shd");
					
					// cube vertices

					float skyboxVertices[] =
					{
						-1.0f,  1.0f, -1.0f,
						-1.0f, -1.0f, -1.0f,
						 1.0f, -1.0f, -1.0f,
						 1.0f, -1.0f, -1.0f,
						 1.0f,  1.0f, -1.0f,
						-1.0f,  1.0f, -1.0f,

						-1.0f, -1.0f,  1.0f,
						-1.0f, -1.0f, -1.0f,
						-1.0f,  1.0f, -1.0f,
						-1.0f,  1.0f, -1.0f,
						-1.0f,  1.0f,  1.0f,
						-1.0f, -1.0f,  1.0f,

						 1.0f, -1.0f, -1.0f,
						 1.0f, -1.0f,  1.0f,
						 1.0f,  1.0f,  1.0f,
						 1.0f,  1.0f,  1.0f,
						 1.0f,  1.0f, -1.0f,
						 1.0f, -1.0f, -1.0f,

						-1.0f, -1.0f,  1.0f,
						-1.0f,  1.0f,  1.0f,
						 1.0f,  1.0f,  1.0f,
						 1.0f,  1.0f,  1.0f,
						 1.0f, -1.0f,  1.0f,
						-1.0f, -1.0f,  1.0f,

						-1.0f,  1.0f, -1.0f,
						 1.0f,  1.0f, -1.0f,
						 1.0f,  1.0f,  1.0f,
						 1.0f,  1.0f,  1.0f,
						-1.0f,  1.0f,  1.0f,
						-1.0f,  1.0f, -1.0f,

						-1.0f, -1.0f, -1.0f,
						-1.0f, -1.0f,  1.0f,
						 1.0f, -1.0f, -1.0f,
						 1.0f, -1.0f, -1.0f,
						-1.0f, -1.0f,  1.0f,
						 1.0f, -1.0f,  1.0f
					};

					VAO = 0;
					VBO = 0;
					TextureId = 0;
					Instances = 0;

					// skybox VAO

					glGenVertexArrays(1, &VAO);
					glGenBuffers(1, &VBO);
					glBindVertexArray(VAO);
					glBindBuffer(GL_ARRAY_BUFFER, VBO);
					glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
					glEnableVertexAttribArray(0);
					glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

					// remove 'sky' extension from screenname to load textures

					std::string path = vml::strings::SplitPath::RemoveExtension(ResourceFileName) +"\\";

					std::vector<std::string> faces
					{
						path + "right.jpg",
						path + "left.jpg",
						path + "top.jpg",
						path + "bottom.jpg",
						path + "front.jpg",
						path + "back.jpg"
					};

					glGenTextures(1, &TextureId);
					glBindTexture(GL_TEXTURE_CUBE_MAP, TextureId);

					int width, height, nrChannels;

					for (size_t i = 0; i < faces.size(); i++)
					{

						std::string textfilename = vml::strings::StringUtils::TrimAndLower(faces[i]);

						unsigned char *data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);

						if (data)
							glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + (int)i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
						else
							vml::os::Error("Cubemap texture failed to load at path: %s", textfilename.c_str());

						stbi_image_free(data);

					}

					// set texture parameters

					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
				}

				~SkyBox()
				{
					Log.Out("SkyBox : ", "Releasing instance of SkyBox", ResourceFileName.c_str());
					
					vml::ShaderStore->UnLoad(Shader->GetResourceFileName());

					glDeleteVertexArrays(1, &VAO);
					glDeleteBuffers(1, &VAO);
					glDeleteTextures(1, &TextureId);
				}
		};
	}
}
