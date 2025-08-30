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

namespace vml
{
	namespace glmaterials
	{

		////////////////////////////////////////////////////
		// argument class used for passing parameter 
		// during class construction time

		class MaterialArgs
		{

			private:

				vml::colors::RGBA	Ambient;			// ambient component
				vml::colors::RGBA	Diffuse;			// diffuse component
				vml::colors::RGBA	Specular;			// specular component
				vml::colors::RGBA	Emission;			// emission component
				float				Shininess;			// shininess component

			public:

				// ----------------------------------------------------------------
				// value getters

				const vml::colors::RGBA &GetAmbient() const { return Ambient; }
				const vml::colors::RGBA &GetDiffuse() const { return Diffuse; }
				const vml::colors::RGBA &GetSpecular() const { return Specular; }
				const vml::colors::RGBA &GetEmission() const { return Emission; }
				float GetShininess() const { return Shininess; }

				// ----------------------------------------------------------------
				// ctor / dtor

				MaterialArgs(vml::colors::RGBA	ambient,
							 vml::colors::RGBA	diffuse,
							 vml::colors::RGBA	specular,
							 vml::colors::RGBA	emission,
							 float				shininess)
				{
					Ambient   = ambient;			
					Diffuse   = diffuse;			
					Specular  = specular;			
					Emission  = emission;			
					Shininess = shininess;			
				}

				~MaterialArgs()
				{
				}
			};

			////////////////////////////////////////////////////////////////
			// material class for rendering not that this class is intended
			// for simple rendering , for more advanced see documentation

			class GlMaterial : public vml::Asset
			{

				private:

					// ---------------------------------------------------------------
					// private data

					vml::colors::RGBA	Ambient;			// ambient component
					vml::colors::RGBA	Diffuse;			// diffuse component
					vml::colors::RGBA	Specular;			// specular component
					vml::colors::RGBA	Emission;			// emission component
					float				Shininess;			// shininess component

				public:

					// ---------------------------------------------------------------
					// getters functions

					const vml::colors::RGBA &GetAmbient() const { return Ambient; }
					const vml::colors::RGBA &GetDiffuse() const { return Diffuse; }
					const vml::colors::RGBA &GetSpecular() const { return Specular; }
					const vml::colors::RGBA &GetEmission() const { return Emission; }
					float GetAmbientR() const { return Ambient[0]; }
					float GetAmbientG() const { return Ambient[1]; }
					float GetAmbientB() const { return Ambient[2]; }
					float GetAmbientA() const { return Ambient[3]; }
					float GetDiffuseR() const { return Diffuse[0]; }
					float GetDiffuseG() const { return Diffuse[1]; }
					float GetDiffuseB() const { return Diffuse[2]; }
					float GetDiffuseA() const { return Diffuse[3]; }
					float GetSpecularR() const { return Specular[0]; }
					float GetSpecularG() const { return Specular[1]; }
					float GetSpecularB() const { return Specular[2]; }
					float GetSpecularA() const { return Specular[3]; }
					float GetShininess() const { return Shininess; }

					// ---------------------------------------------------------------
					// dump info

					const std::string Dump()
					{
						std::string str;
						str += vml::strings::StringFormat::Text("Full path filename : {0}\n", ResourceFileName.c_str());
						str += vml::strings::StringFormat::Text("File extension     : {0}\n", vml::strings::SplitPath::GetExtension(ResourceFileName).c_str());
						str += vml::strings::StringFormat::Text("File directory     : {0}\n", vml::strings::SplitPath::GetDirectory(ResourceFileName).c_str());
						str += vml::strings::StringFormat::Text("File path          : {0}\n", vml::strings::SplitPath::GetDrive(ResourceFileName).c_str());
						str += vml::strings::StringFormat::Text("Ambient            : {0}, {1}, {2}, {3}\n", Ambient[0], Ambient[1], Ambient[2], Ambient[3]);
						str += vml::strings::StringFormat::Text("Diffuse            : {0}, {1}, {2}, {3}\n", Diffuse[0], Diffuse[1], Diffuse[2], Diffuse[3]);
						str += vml::strings::StringFormat::Text("Specular           : {0}, {1}, {2}, {3}\n", Specular[0], Specular[1], Specular[2], Specular[3]);
						str += vml::strings::StringFormat::Text("Shininess          : {0}\n", Shininess);
						return str;
					}

					// ---------------------------------------------------------------
					// ctor / dtor

					GlMaterial(const std::string &resourcefilename, void *args) : vml::Asset(resourcefilename,"Material",args)
					{
						// check extension

						std::string Ext = vml::strings::SplitPath::GetExtension(ResourceFileName);

						if (Ext != "mtl")
						{
							vml::os::Error("Material %s : bad extension ( %s )", ResourceFileName.c_str(), Ext.c_str());
						}

						MaterialArgs *pArgs = (MaterialArgs*)args;

						Ambient   = pArgs->GetAmbient();
						Diffuse   = pArgs->GetDiffuse();
						Specular  = pArgs->GetSpecular();
						Emission  = pArgs->GetEmission();
						Shininess = pArgs->GetShininess();
					}

					~GlMaterial()
					{
						Log.Out("Materials", "Releasing instance of GLMaterial", ResourceFileName.c_str());
					}

		};
	}
}
