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

	namespace shaders
	{
		
		class ShaderStore : public vml::AssetStore<GlShaderProgram> 
		{

			public:

				// -----------------------------------------------------------------------------------
				// debug shaders

				GlShaderProgram *SingleColorShader;
				GlShaderProgram *ColorShader;
				GlShaderProgram *TextureShader;
				GlShaderProgram *TextureShaderAlpha;
				GlShaderProgram *TextureShaderAlpha2;
				GlShaderProgram *TextureShaderAlphaSheet;
				GlShaderProgram *TextureShaderAlphaLevelMap;
				GlShaderProgram *TextureShaderAlphaSmoke;
				GlShaderProgram *DirectionalLightShader;
				GlShaderProgram *PointLightShader;
				GlShaderProgram *CheckeredShader;
				GlShaderProgram *CheckeredPointLightShader;
				GlShaderProgram *CheckeredDirLightShader;
				GlShaderProgram *TexturedDirectionalLightShader;
				GlShaderProgram *PBRShader;
				GlShaderProgram *HudShader;
				GlShaderProgram *HorzHudShader;

				//---------------------------------------------------------------------
				// add new shader

				GlShaderProgram *Load(const std::string &screenname, void *args = nullptr)
				{
					return vml::AssetStore<GlShaderProgram>::Load( vml::Paths.GetDir("shaders\\") +
																   vml::GlWindow.GetGlFallBackVersionString() + "\\" + 
															       vml::strings::StringUtils::TrimAndLower(screenname),
																   args );
				}
				
				//---------------------------------------------------------------------
				// unloads shader
				
				bool UnLoad(const std::string &screenname)
				{
					return vml::AssetStore<GlShaderProgram>::UnLoad(screenname);
				}
			
				//---------------------------------------------------------------------
				// cache shaders

				void Init()
				{
					Log.Out("Shader Manager", "*Initting Shaders*");

					// cache debug shaders
					
					SingleColorShader				= Load("debug\\debug_single_color.shd");
					ColorShader						= Load("debug\\debug_color.shd");
					TextureShader					= Load("debug\\debug_texture.shd");
					TextureShaderAlpha			    = Load("debug\\debug_texture_alpha.shd");
					TextureShaderAlpha2				= Load("debug\\debug_texture_alpha2.shd");
					TextureShaderAlphaSheet			= Load("debug\\debug_texture_alpha_sheet.shd");
					TextureShaderAlphaSmoke			= Load("debug\\debug_texture_alpha_smoke.shd");
					TextureShaderAlphaLevelMap		= Load("debug\\debug_texture_alpha_levelmap.shd");
					DirectionalLightShader			= Load("debug\\debug_phong_dir.shd");
					PointLightShader				= Load("debug\\debug_phong_point.shd");
					CheckeredShader					= Load("debug\\debug_checkered.shd");
					CheckeredPointLightShader		= Load("debug\\debug_checkered_phong_point.shd");
					CheckeredDirLightShader			= Load("debug\\debug_checkered_phong_dir.shd");
					TexturedDirectionalLightShader	= Load("debug\\debug_texture_phong_dir.shd");
					PBRShader						= Load("pbr\\pbr_point_light.shd");
					HudShader						= Load("fa2040\\hud.shd");
					HorzHudShader					= Load("fa2040\\hudhorz.shd");
				}

				//---------------------------------------------------------------------
				// ctor / dtor

				ShaderStore(const std::string &name, unsigned int flags = VERBOSE) : vml::AssetStore<GlShaderProgram>(name,flags)
				{
					SingleColorShader				= nullptr;
					ColorShader						= nullptr;
					TextureShader					= nullptr;
					TextureShaderAlpha				= nullptr;
					TextureShaderAlpha2				= nullptr;
					TextureShaderAlphaSheet			= nullptr;
					TextureShaderAlphaSmoke			= nullptr;
					TextureShaderAlphaLevelMap		= nullptr;
					DirectionalLightShader			= nullptr;
					PointLightShader				= nullptr;
					CheckeredShader					= nullptr;
					CheckeredPointLightShader		= nullptr;
					CheckeredDirLightShader			= nullptr;
					TexturedDirectionalLightShader  = nullptr;
					PBRShader					    = nullptr;
					HudShader						= nullptr;
					HorzHudShader					= nullptr;
				}

				~ShaderStore()
				{
				
				}

		};

	} // end of shaders namespace

} // end of vml namespace
