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

////////////////////////////////////////////////////////////
// shader resource manager node class

namespace vml
{

	namespace shaders
	{

		/////////////////////////////////////////////////////////
		// shader argument class, used only for 
		// consistency around other managed classes

		class ShaderProgramArgs
		{
			private:
			public:

				// -----------------------------------------------------------------------
				// ctor / dtor

				ShaderProgramArgs()
				{}

				~ShaderProgramArgs()
				{}
		};

		////////////////////////////////////////////////////////
		// opengl shader class

		class GlShader
		{

			private:

				GLenum		Type;				// type of shader , vertex or fragment
				GLuint		Id;					// the shader program identifier
				std::string ResourceFileName;	// shader filename

				// -----------------------------------------------------------------------
				// copy constructor is private
				// no copies allowed since classes
				// are referenced

				GlShader(const GlShader &shader){}

				// -----------------------------------------------------------------------
				// overload operator = is private
				// no copies allowed since classes
				// are referenced

				GlShader &operator = (const GlShader &shader)
				{
					return *this;
				}

				// -----------------------------------------------------------------------
				// compile shader

				void Compile(const std::string &source)
				{

					if (source.empty())
						vml::os::Error("CGlShaderProgram %s : shader buffer is empty",ResourceFileName.c_str());

					const char *code = reinterpret_cast<const GLchar *>(source.c_str());

					int compiled;

					glShaderSource(Id, 1, &code, NULL);
					glCompileShader(Id);
					glGetShaderiv(Id, GL_COMPILE_STATUS, &compiled);

					if (!compiled)
					{
						vml::os::Error("CGlShaderProgram %s : cannot compile file %s",ResourceFileName.c_str(),GetInfoLog().c_str());
						glDeleteShader(Id);
					}

				}

			public:

				// -----------------------------------------------------------------------
				// get info log for this shader

				const std::string GetInfoLog()
				{
					GLsizei infoLogSize = 0;
					std::string infoLog;
					glGetShaderiv(Id, GL_INFO_LOG_LENGTH, &infoLogSize);
					infoLog.resize(infoLogSize);
					glGetShaderInfoLog(Id, infoLogSize, &infoLogSize, &infoLog[0]);
					return infoLog;
				}

				// -----------------------------------------------------------------------
				// load shader program,no args needed

				bool LoadShader(const std::string &filename)
				{
					if (filename.empty())
						vml::os::Error("CGlShaderProgram %s : filename is empty",filename.c_str());

					ResourceFileName = vml::strings::StringUtils::TrimAndLower(filename);
				
					std::ifstream file(ResourceFileName.c_str(), std::ios::binary);

					if (!file.is_open())
						vml::os::Error("CGlShaderProgram %s : %s , cannot open file",GetTypeString().c_str(),ResourceFileName.c_str());

					// load source file

					std::string source;
					file.seekg(0, std::ios::end);
					unsigned int fileSize = static_cast<unsigned int>(file.tellg());
					source.resize(fileSize);
					file.seekg(0, std::ios::beg);
					file.read(&source[0], fileSize);
					file.close();

					// compile

					Compile(source);

					return true;
				}
			
				// -----------------------------------------------------------------------
				// getters functions

				GLuint GetID() const
				{
					return Id;
				}

				// -----------------------------------------------------------------------
				// gets shader type , fragment or vertex shader

				const std::string GetTypeString() const
				{
					switch (Type)
					{
						case GL_VERTEX_SHADER   : return "Vertex Shader";
						case GL_FRAGMENT_SHADER : return "Pixel Shader";
					}
					return "type not recognized";
				}

				// -----------------------------------------------------------------------
				// gets filename

				const std::string &GetResourceFileName() const
				{
					return ResourceFileName;
				}

				// -----------------------------------------------------------------------
				// ctor / dtor

				GlShader(GLenum shaderType)
				{
					Type = shaderType;
					Id = glCreateShader(shaderType);
				}

				~GlShader()
				{
					glDeleteShader(Id);
				}

		};

		////////////////////////////////////////////////////////////
		// shader resource manager node class

		class GlShaderProgram : public vml::Asset
		{

			private:

				// -----------------------------------------------------------------------

				static const int MAX_SAMPLER_LOCATIONS = 8;

				// -----------------------------------------------------------------------

				GLuint		ShaderType;
				GLuint		Id;											// shader id
				GLint		ViewMatrixLocation;							// view matrix location
				GLint		NormalMatrixLocation;						// normal matrix location
				GLint		ProjectionMatrixLocation;					// projection matrix location
				GLint		ModelMatrixLocation;						// model matrix location
				GLint		ModelViewMatrixLocation;					// model * view matrix location
				GLint		ModelViewProjectionMatrixLocation;			// model * view * projection matrix location

				// -----------------------------------------------------------------------
				// single color attribute 

				GLint		ColorLocation;
			
				// -----------------------------------------------------------------------
				// material attributes 

				GLint		MaterialAmbientLocation;
				GLint		MaterialDiffuseLocation;
				GLint		MaterialSpecularLocation;
				GLint		MaterialShininessLocation;

				// -----------------------------------------------------------------------
				// light attributes for directional light

				GLint		LightAmbientLocation;
				GLint		LightDiffuseLocation;
				GLint		LightSpecularLocation;
				GLint		LightDirectionLocation;

				// -----------------------------------------------------------------------
				// light attributes for point light

				GLint		LightPowerLocation;
				GLint		LightCameraSpaceLocation;
				GLint		LightKqLocation;

				// -----------------------------------------------------------------------
				// light attributes for pbr light

				GLint		AlbedoLocation;
				GLint		MetallicLocation;
				GLint		RoughnessLocation;
				GLint		AOLocation;

				// -----------------------------------------------------------------------
				// asset type

				std::string ObjectType;

				//GLint		SamplerLocations[ MAX_SAMPLER_LOCATIONS];	// enough space for textures samplers
			
				void UpLoadShaderLocations(const std::string &noextfilename )
				{
					std::string shadername = vml::strings::SplitPath::GetTitle(noextfilename);
					
					if (shadername == "debug_single_color")
					{
						ShaderType = COSTANT_COLOR;

						// upload location
		
						ColorLocation = glGetUniformLocation(Id, "Color");

						// validate locations

						if (ColorLocation == -1) vml::os::Error("GlProgram : debug_single_color requires 'Color' uniform, check shader source code");

						return;
					}

					if (shadername == "debug_color")
					{
				
						ShaderType = PER_VERTEX_COLOR;

						// no location to bind here

						return;
					}

					if (shadername == "debug_phong_dir")
					{

						ShaderType = DIRECTIONAL_LIGHT;

						// upload locations
						
						MaterialAmbientLocation   = glGetUniformLocation(Id, "Material.ambient");
						MaterialDiffuseLocation   = glGetUniformLocation(Id, "Material.diffuse");
						MaterialSpecularLocation  = glGetUniformLocation(Id, "Material.specular");
						MaterialShininessLocation = glGetUniformLocation(Id, "Material.shininess");
						LightAmbientLocation      = glGetUniformLocation(Id, "DirectionalLight.ambient");
						LightDiffuseLocation      = glGetUniformLocation(Id, "DirectionalLight.diffuse");
						LightSpecularLocation     = glGetUniformLocation(Id, "DirectionalLight.specular");
						LightDirectionLocation    = glGetUniformLocation(Id, "DirectionalLight.direction");
						LightPowerLocation        = glGetUniformLocation(Id, "DirectionalLight.power");
						LightCameraSpaceLocation  = glGetUniformLocation(Id, "DirectionalLight.cameraspacedirection");
						
						// validate locations
						
						if (MaterialAmbientLocation   == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'Material.ambient' uniform, check shader source code");
						if (MaterialDiffuseLocation   == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'MaterialDiffuseLocation' uniform, check shader source code");
						if (MaterialSpecularLocation  == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'MaterialSpecularLocation' uniform, check shader source code");
						if (MaterialShininessLocation == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'MaterialShininessLocation' uniform, check shader source code");
						
						if (LightAmbientLocation      == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'DirectionalLight.ambient' uniform, check shader source code");
						if (LightDiffuseLocation      == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'DirectionalLight.diffuse' uniform, check shader source code");
						if (LightSpecularLocation     == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'DirectionalLight.specular' uniform, check shader source code");
						if (LightPowerLocation        == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'DirectionalLight.power' uniform, check shader source code");
						if (LightCameraSpaceLocation  == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'DirectionalLight.cameraspacedirection' uniform, check shader source code");
												
						return;
					}

					if (shadername == "debug_phong_point")
					{
						ShaderType = POINT_LIGHT;

						// upload locations 
						
						MaterialAmbientLocation   = glGetUniformLocation(Id, "Material.ambient");
						MaterialDiffuseLocation   = glGetUniformLocation(Id, "Material.diffuse");
						MaterialSpecularLocation  = glGetUniformLocation(Id, "Material.specular");
						MaterialShininessLocation = glGetUniformLocation(Id, "Material.shininess");
						LightAmbientLocation      = glGetUniformLocation(Id, "PointLight.ambient");
						LightDiffuseLocation      = glGetUniformLocation(Id, "PointLight.diffuse");
						LightSpecularLocation     = glGetUniformLocation(Id, "PointLight.specular");
						LightDirectionLocation    = glGetUniformLocation(Id, "PointLight.direction");
						LightPowerLocation        = glGetUniformLocation(Id, "PointLight.power");
						LightKqLocation			  = glGetUniformLocation(Id, "PointLight.kq");
						LightCameraSpaceLocation  = glGetUniformLocation(Id, "PointLight.cameraspaceposition");

						// validate locations
						
						if (MaterialAmbientLocation   == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'Material.ambient' uniform, check shader source code");
						if (MaterialDiffuseLocation   == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'MaterialDiffuseLocation' uniform, check shader source code");
						if (MaterialSpecularLocation  == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'MaterialSpecularLocation' uniform, check shader source code");
						if (MaterialShininessLocation == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'MaterialShininessLocation' uniform, check shader source code");
						
						if (LightAmbientLocation     == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'PointLight.ambient' uniform, check shader source code");
						if (LightDiffuseLocation     == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'PointLight.diffuse' uniform, check shader source code");
						if (LightSpecularLocation    == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'PointLight.specular' uniform, check shader source code");
						if (LightPowerLocation       == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'PointLight.power' uniform, check shader source code");
						if (LightCameraSpaceLocation == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'PointLight.cameraspaceposition' uniform, check shader source code");
						if (LightKqLocation          == -1) vml::os::Error("GlProgram : debug_phong_dir requires 'PointLight.kq' uniform, check shader source code");
						
						return;
					}

					if (shadername == "debug_texture")
					{
						// no location to bind here

						ShaderType = TEXTURED_NO_LIGHT;

						// texture sampler

						glUniform1i(glGetUniformLocation(Id, "TextureSampler"), 0);

						return;
					}

					if (shadername == "debug_texture_alpha")
					{
						// no location to bind here

						ShaderType = TEXTURED_TRANSPARENT;

	//					AlphaLocation = glGetUniformLocation(Id, "Alpha");
					
					//	if (AlphaLocation == -1) vml::os::Error("GlProgram : texture alpha requires 'Alpha' uniform, check shader source code");

						// texture sampler

						glUniform1i(glGetUniformLocation(Id, "TextureSampler"), 0);

						return;
					}

					if (shadername == "debug_texture_alpha_sheet")
					{
						// no location to bind here

						ShaderType = TEXTURED_TRANSPARENT;

		//				AlphaLocation = glGetUniformLocation(Id, "Alpha");

			//			if (AlphaLocation == -1) vml::os::Error("GlProgram : texture alpha requires 'Alpha' uniform, check shader source code");

						// texture sampler

						glUniform1i(glGetUniformLocation(Id, "TextureSampler"), 0);

						return;
					}

					if (shadername == "debug_texture_phong_dir")
					{
						ShaderType = TEXTURED_DIRECTIONAL_LIGHT;

						// upload locations

						LightAmbientLocation     = glGetUniformLocation(Id, "DirectionalLight.ambient");
						LightDiffuseLocation     = glGetUniformLocation(Id, "DirectionalLight.diffuse");
						LightSpecularLocation    = glGetUniformLocation(Id, "DirectionalLight.specular");
						LightDirectionLocation   = glGetUniformLocation(Id, "DirectionalLight.direction");
						LightPowerLocation       = glGetUniformLocation(Id, "DirectionalLight.power");
						LightCameraSpaceLocation = glGetUniformLocation(Id, "DirectionalLight.cameraspacedirection");

						// validate locations

						if (LightAmbientLocation     == -1) vml::os::Error("GlProgram : debug_texture_phong_dir requires 'DirectionalLight.ambient' uniform, check shader source code");
						if (LightDiffuseLocation     == -1) vml::os::Error("GlProgram : debug_texture_phong_dir requires 'DirectionalLight.diffuse' uniform, check shader source code");
						if (LightSpecularLocation    == -1) vml::os::Error("GlProgram : debug_texture_phong_dir requires 'DirectionalLight.specular' uniform, check shader source code");
						if (LightPowerLocation       == -1) vml::os::Error("GlProgram : debug_texture_phong_dir requires 'DirectionalLight.power' uniform, check shader source code");
						if (LightCameraSpaceLocation == -1) vml::os::Error("GlProgram : debug_texture_phong_dir requires 'DirectionalLight.cameraspacedirection' uniform, check shader source code");

						// texture sampler

						glUniform1i(glGetUniformLocation(Id, "TextureSampler"), 0);

						return;
					}

					if (shadername == "font")
					{
						// no location to bind here

						ShaderType = FONT;

						// texture sampler

						glUniform1i(glGetUniformLocation(Id, "TextureSampler"), 0);

						return;
					}

					if (shadername == "pbr_point_light")
					{
						ShaderType = PBR_POINT_LIGHT;

						// upload locations

						AlbedoLocation    = glGetUniformLocation(Id, "albedo");
						MetallicLocation  = glGetUniformLocation(Id, "metallic");
						RoughnessLocation = glGetUniformLocation(Id, "roughness");
						AOLocation		  = glGetUniformLocation(Id, "ao");

						// validate locations

						if (AlbedoLocation    == -1) vml::os::Error("GlProgram : pbr_point_light requires 'Albedo' uniform, check shader source code");
						if (MetallicLocation  == -1) vml::os::Error("GlProgram : pbr_point_light requires 'Metallic' uniform, check shader source code");
						if (RoughnessLocation == -1) vml::os::Error("GlProgram : pbr_point_light requires 'Roughness' uniform, check shader source code");
						if (AOLocation        == -1) vml::os::Error("GlProgram : pbr_point_light requires 'AO' uniform, check shader source code");

						return;
					}


				//	vml::os::Message::Warning("%s %s\n", shadername.c_str(), GetTypeString().c_str());
				
				}

			public:

				// -----------------------------------------------------------------------
				// Attributes layouts.

				static const int ATTRIBUTE_POSITION		= 0;
				static const int ATTRIBUTE_NORMAL		= 1;
				static const int ATTRIBUTE_COLOR		= 2;
				static const int ATTRIBUTE_TEXCOORD		= 3;

				// -----------------------------------------------------------------------
				// Specific shader upload parmeters

				static const unsigned int CUSTOM					 = 0;
				static const unsigned int COSTANT_COLOR				 = 1;
				static const unsigned int PER_VERTEX_COLOR			 = 2;
				static const unsigned int DIRECTIONAL_LIGHT			 = 3;
				static const unsigned int POINT_LIGHT				 = 4;
				static const unsigned int TEXTURED_NO_LIGHT			 = 5;
				static const unsigned int TEXTURED_TRANSPARENT		 = 6;
				static const unsigned int TEXTURED_DIRECTIONAL_LIGHT = 7;
				static const unsigned int PBR_POINT_LIGHT			 = 8;
				static const unsigned int FONT						 = 9;

				// -----------------------------------------------------------------------
				// use this glprogram

				void Use()
				{
					glUseProgram(Id);
				}

				// -----------------------------------------------------------------------
				// unuse this glprogram

				void UnUse()
				{
					glUseProgram(0);
				}
				
				// -----------------------------------------------------------------------
				// getters

				// -----------------------------------------------------------------------
				// get resource identification parms

				GLuint GetID() const { return Id; }
				GLuint GetType() const { return ShaderType; }

				const std::string GetTypeString() const
				{
					switch (ShaderType)
					{
						case CUSTOM						: return "Custom";						break;
						case COSTANT_COLOR				: return "Costant Color";				break;
						case PER_VERTEX_COLOR			: return "Per Vertex Color";			break;
						case DIRECTIONAL_LIGHT			: return "Directional Light";			break;
						case POINT_LIGHT				: return "Point Light";					break;
						case TEXTURED_NO_LIGHT			: return "Textured unlit";				break;
						case TEXTURED_DIRECTIONAL_LIGHT : return "Textured Directional Light";	break;
						case PBR_POINT_LIGHT			: return "Pbr Point Light";				break;
						case FONT						: return "Font";						break;
					}
				
					return "Unknown Shader Type";
				}

				// -----------------------------------------------------------------------
				// get transformation locations

				GLint GetViewMatrixLocation() const { return ViewMatrixLocation; }
				GLint GetModelMatrixLocation() const { return ModelMatrixLocation; }
				GLint GetProjectionMatrixLocation() const { return ProjectionMatrixLocation; }
				GLint GetNormalMatrixLocation() const { return NormalMatrixLocation; }
				GLint GetModelViewMatrixLocation() const { return ModelViewMatrixLocation; }
				GLint GetModelViewProjectionMatrixLocation() const { return ModelViewProjectionMatrixLocation; }

				// -----------------------------------------------------------------------
				// get debug color locations

				GLint GetColorLocation() const { return ColorLocation; }
			
				// -----------------------------------------------------------------------
				// get material locations

				GLint GetMaterialAmbientLocation() const { return MaterialAmbientLocation; }
				GLint GetMaterialDiffuseLocation() const { return MaterialDiffuseLocation; }
				GLint GetMaterialSpecularLocation() const { return MaterialSpecularLocation; }
				GLint GetMaterialShininessLocation() const { return MaterialShininessLocation; }

				// -----------------------------------------------------------------------
				// get light locations

				GLint GetLightAmbientLocation() const { return LightAmbientLocation; }
				GLint GetLightDiffuseLocation() const { return LightDiffuseLocation; }
				GLint GetLightSpecularLocation() const { return LightSpecularLocation; }
				GLint GetLightDirectionLocation() const { return LightDirectionLocation; }
				GLint GetLightPowerLocation() const { return LightPowerLocation; }
				GLint GetLightCameraSpaceLocation() const { return LightCameraSpaceLocation; }
				GLint GetLightKqLocation() const { return LightKqLocation; }

				// -----------------------------------------------------------------------
				// get pbr light locations

				GLint GetAlbedoLocation() const { return AlbedoLocation; }
				GLint GetAOLocation() const { return AOLocation; }
				GLint GetMetallicLocation() const { return MetallicLocation; }
				GLint GetRoughnessLocation() const { return RoughnessLocation; }

				// -----------------------------------------------------------------------
				// get asset type

				const std::string &GetObjectType() const { return ObjectType; }

				// -----------------------------------------------------------------------
				// utility uniform functions
				
				void SetBoolUniform(const std::string &name, bool value) const { glUniform1i(glGetUniformLocation(Id, name.c_str()), (int)value); }
				void SetIntUniform(const std::string &name, int value) const { glUniform1i(glGetUniformLocation(Id, name.c_str()), value); }
				void SetFloatUniform(const std::string &name, float value) const {	glUniform1f(glGetUniformLocation(Id, name.c_str()), value); }
				void SetVec2Uniform(const std::string &name, const glm::vec2 &value) const { glUniform2fv(glGetUniformLocation(Id, name.c_str()), 1, &value[0]); }
				void SetVec2Uniform(const std::string &name, float x, float y) const {	glUniform2f(glGetUniformLocation(Id, name.c_str()), x, y); }
				void SetVec3Uniform(const std::string &name, const glm::vec3 &value) const { glUniform3fv(glGetUniformLocation(Id, name.c_str()), 1, &value[0]); }
				void SetVec3Uniform(const std::string &name, float x, float y, float z) const { glUniform3f(glGetUniformLocation(Id, name.c_str()), x, y, z); }
				void SetVec4Uniform(const std::string &name, const glm::vec4 &value) const	{ glUniform4fv(glGetUniformLocation(Id, name.c_str()), 1, &value[0]); }
				void SetVec4Uniform(const std::string &name, float x, float y, float z, float w) const	{ glUniform4f(glGetUniformLocation(Id, name.c_str()), x, y, z, w); }
				void SetMat2Uniform(const std::string &name, const glm::mat2 &mat) const { glUniformMatrix2fv(glGetUniformLocation(Id, name.c_str()), 1, GL_FALSE, &mat[0][0]); }
				void SetMat3Uniform(const std::string &name, const glm::mat3 &mat) const {	glUniformMatrix3fv(glGetUniformLocation(Id, name.c_str()), 1, GL_FALSE, &mat[0][0]); }
				void SetMat4Uniform(const std::string &name, const glm::mat4 &mat) const {	glUniformMatrix4fv(glGetUniformLocation(Id, name.c_str()), 1, GL_FALSE, &mat[0][0]); }

				// -----------------------------------------------------------------------
				// dump info

				const std::string Dump()
				{
					std::string text;
					text += vml::strings::StringFormat::Text("Full path filename : {0}\n", ResourceFileName.c_str());
					text += vml::strings::StringFormat::Text("File directory     : {0}\n", vml::strings::SplitPath::GetDirectory(ResourceFileName).c_str());
					text += vml::strings::StringFormat::Text("File extension     : {0}\n", vml::strings::SplitPath::GetExtension(ResourceFileName).c_str());
					text += vml::strings::StringFormat::Text("File path          : {0}\n", vml::strings::SplitPath::GetDrive(ResourceFileName).c_str());
					text += vml::strings::StringFormat::Text("Id				   : {0}\n", Id);
					text += vml::strings::StringFormat::Text("Type			   : {0}\n", GetTypeString().c_str());
					text += vml::strings::StringFormat::Text("Instances : {0}\n", GetInstancesCount());
					return text;
				}

				// -----------------------------------------------------------------------
				// ctor / dtor

				GlShaderProgram(const std::string &resourcefilename,void *args=nullptr) : vml::Asset( resourcefilename,"Shader",args)
				{
					// uses raii paradigm to load shader resource
					// ResourceFileName is initted in base class

					ShaderType						  =  CUSTOM;
					Id								  =  0;
					
					// mandatory locations

					ViewMatrixLocation				  = -1;
					NormalMatrixLocation			  = -1;
					ProjectionMatrixLocation		  = -1;
					ModelViewMatrixLocation			  = -1;
					ModelMatrixLocation				  = -1;
					ModelViewProjectionMatrixLocation = -1;
					
					// locaation for single color

					ColorLocation					  = -1;
				
					// locataions for point / direct lightinign

					LightAmbientLocation			  = -1;
					LightDiffuseLocation			  = -1;
					LightSpecularLocation			  = -1;
					LightDirectionLocation			  = -1;
					LightPowerLocation				  = -1;
					LightCameraSpaceLocation		  = -1;
					LightKqLocation					  = -1;

					// locataions for pbr lightining

					AlbedoLocation					  = -1;
					MetallicLocation				  = -1;
					RoughnessLocation				  = -1;
					AOLocation						  = -1;
			//		AlphaLocation					  = -1;

					// asset type

					ObjectType						  = "Shader";

					// check extension

					std::string Ext = vml::strings::SplitPath::GetExtension(ResourceFileName);

					if (Ext != "shd")
						vml::os::Error("GlProgram %s : bad extension ( %s )",ResourceFileName.c_str(),Ext.c_str());

					// remove extension substring

					std::string NoExtFileName = vml::strings::SplitPath::RemoveExtension(ResourceFileName);

					// path for vertex and fragment shaders

					std::string VertexShaderName = NoExtFileName + ".vert";

					std::string FragmentShaderName = NoExtFileName + ".frag";

					// initialize and create shaders

					GlShader *shVertex = new GlShader(GL_VERTEX_SHADER);
					GlShader *shFragment = new GlShader(GL_FRAGMENT_SHADER);

					// load shaders from file path

					shVertex->LoadShader(VertexShaderName);
					shFragment->LoadShader(FragmentShaderName);

					// once shaders are loaded , attach them to the shader program 

					Id = glCreateProgram();

					if (Id == 0)
						vml::os::Error("GlProgram : error creating gl program");

					glAttachShader(Id, shVertex->GetID());
					glAttachShader(Id, shFragment->GetID());

					// link 

					int linked;

					glLinkProgram(Id);

					glGetProgramiv(Id, GL_LINK_STATUS, &linked);

					if (!linked)
					{
						glDeleteProgram(Id);
					
						GLsizei infoLogSize = 0;
						std::string infoLog;
						glGetProgramiv(Id, GL_INFO_LOG_LENGTH, &infoLogSize);
						infoLog.resize(infoLogSize);
						glGetProgramInfoLog(Id, infoLogSize, &infoLogSize, &infoLog[0]);

						vml::os::Error("GlProgram : Program linking error! %s", infoLog.c_str());
					}

					// detach shaders after linking

					glDetachShader(Id, shVertex->GetID());
					glDetachShader(Id, shFragment->GetID());

					// delete shaders

					delete shVertex;
					delete shFragment;
					
					shVertex=nullptr;
					shFragment = nullptr;

					// get uniform locations

					glUseProgram(Id);

					NormalMatrixLocation			  = glGetUniformLocation(Id, "NormalMatrix");
					ViewMatrixLocation				  = glGetUniformLocation(Id, "ViewMatrix");
					ModelMatrixLocation				  = glGetUniformLocation(Id, "ModelMatrix");
					ModelViewMatrixLocation			  = glGetUniformLocation(Id, "ModelViewMatrix");
					ProjectionMatrixLocation		  = glGetUniformLocation(Id, "ProjectionMatrix");
					ModelViewProjectionMatrixLocation = glGetUniformLocation(Id, "ModelViewProjectionMatrix");

					// upload shader locations based on shader type

					UpLoadShaderLocations(NoExtFileName);

					//  unuse this shader once it is loaded

					glUseProgram(0);

				}

				~GlShaderProgram()
				{
					glDeleteProgram(Id);
					glUseProgram(0);
					Log.Out("GlShaderProgram", "Releasing instance of GLShaderProgram", ResourceFileName.c_str());
				}

		};

	}	// end of shaders namespace

}	// end of vml namespace


