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

		class MaterialStore : public vml::AssetStore<GlMaterial>
		{

			public:

				//---------------------------------------------------------------------

				GlMaterial *DebugMaterial;
				GlMaterial *BlackPlasticMaterial;
				GlMaterial *BlackRubberMaterial;
				GlMaterial *BrassMaterial;
				GlMaterial *BronzeMaterial;
				GlMaterial *ChromeMaterial;
				GlMaterial *CopperMaterial;
				GlMaterial *CyanPlasticMaterial;
				GlMaterial *CyanRubberMaterial;
				GlMaterial *EmraldMaterial;
				GlMaterial *GoldMaterial;
				GlMaterial *GreenPlasticMaterial;
				GlMaterial *GreenRubberMaterial;
				GlMaterial *JadeMaterial;
				GlMaterial *ObsidianMaterial;
				GlMaterial *PearlMaterial;
				GlMaterial *RedPlasticMaterial;
				GlMaterial *RedRubberMaterial;
				GlMaterial *RubyMaterial;
				GlMaterial *SilverMaterial;
				GlMaterial *TurquoiseMaterial;
				GlMaterial *WhitePlasticMaterial;
				GlMaterial *WhiteRubberMaterial;
				GlMaterial *YellowPlasticMaterial;
				GlMaterial *YellowRubberMaterial;

				//---------------------------------------------------------------------
				// add new material

				GlMaterial *Load(const std::string &screenname, void *args)
				{
					return vml::AssetStore<GlMaterial>::Load( vml::Paths.GetDir("materials\\") + 
						                                      vml::strings::StringUtils::TrimAndLower(screenname),
						                                      args );
				}
			
				//---------------------------------------------------------------------
				// unloads material
				
				bool UnLoad(const std::string &screenname)
				{
					return vml::AssetStore<GlMaterial>::UnLoad(screenname);
				}
				
				//---------------------------------------------------------------------
				// cache materials

				void Init()
				{
					Log.Out("Material Manager", "*Initting Materials*");

					// cache materials

					DebugMaterial		  = Load("debug.mtl",		  &MaterialArgs(glm::vec4(0.200000f , 0.200000f , 0.200000f , 1.0f),glm::vec4(0.300000f , 0.30000000f , 0.30000000f , 1.0f),glm::vec4(1.00000000f , 1.00000000f , 1.00000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),15.00000000f));
					BlackPlasticMaterial  = Load("blackplastic.mtl",  &MaterialArgs(glm::vec4(0.000000f , 0.000000f , 0.000000f , 1.0f),glm::vec4(0.010000f , 0.01000000f , 0.01000000f , 1.0f),glm::vec4(0.50000000f , 0.50000000f , 0.50000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.25000000f));
					BlackRubberMaterial   = Load("blackrubber.mtl",   &MaterialArgs(glm::vec4(0.020000f , 0.020000f , 0.020000f , 1.0f),glm::vec4(0.010000f , 0.01000000f , 0.01000000f , 1.0f),glm::vec4(0.40000000f , 0.40000000f , 0.40000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.07812500f));
					BrassMaterial		  = Load("brass.mtl",		  &MaterialArgs(glm::vec4(0.329412f , 0.223529f , 0.027451f , 1.0f),glm::vec4(0.780392f , 0.56862700f , 0.11372500f , 1.0f),glm::vec4(0.99215700f , 0.94117600f , 0.80784300f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.21794872f));
					BronzeMaterial		  = Load("bronze.mtl",		  &MaterialArgs(glm::vec4(0.212500f , 0.127500f , 0.054000f , 1.0f),glm::vec4(0.714000f , 0.42840000f , 0.18144000f , 1.0f),glm::vec4(0.39354800f , 0.27190600f , 0.16672100f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.20000000f));
					ChromeMaterial        = Load("chrome.mtl",		  &MaterialArgs(glm::vec4(0.250000f , 0.250000f , 0.250000f , 1.0f),glm::vec4(0.400000f , 0.40000000f , 0.40000000f , 1.0f),glm::vec4(0.77459700f , 0.77459700f , 0.77459700f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.60000000f));
					CopperMaterial		  = Load("copper.mtl",	      &MaterialArgs(glm::vec4(0.191250f , 0.073500f , 0.022500f , 1.0f),glm::vec4(0.703800f , 0.27048000f , 0.08280000f , 1.0f),glm::vec4(0.25677700f , 0.13762200f , 0.08601400f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.10000000f));
					CyanPlasticMaterial   = Load("cyanplastic.mtl",   &MaterialArgs(glm::vec4(0.000000f , 0.100000f , 0.060000f , 1.0f),glm::vec4(0.000000f , 0.50980392f , 0.50980392f , 1.0f),glm::vec4(0.50196078f , 0.50196078f , 0.50196078f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.25000000f));
					CyanRubberMaterial    = Load("cyanrubber.mtl",    &MaterialArgs(glm::vec4(0.000000f , 0.050000f , 0.000000f , 1.0f),glm::vec4(0.400000f , 0.50000000f , 0.50000000f , 1.0f),glm::vec4(0.04000000f , 0.70000000f , 0.70000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.07812500f));
					EmraldMaterial        = Load("emrald.mtl",        &MaterialArgs(glm::vec4(0.021500f , 0.174500f , 0.021500f , 1.0f),glm::vec4(0.075680f , 0.61424000f , 0.07568000f , 1.0f),glm::vec4(0.63300000f , 0.72781100f , 0.63300000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.60000000f));
					GoldMaterial          = Load("gold.mtl",          &MaterialArgs(glm::vec4(0.247250f , 0.199500f , 0.074500f , 1.0f),glm::vec4(0.751640f , 0.60648000f , 0.22648000f , 1.0f),glm::vec4(0.62828100f , 0.55580200f , 0.36606500f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.40000000f));
					GreenPlasticMaterial  = Load("greenplastic.mtl",  &MaterialArgs(glm::vec4(0.000000f , 0.000000f , 0.000000f , 1.0f),glm::vec4(0.100000f , 0.35000000f , 0.10000000f , 1.0f),glm::vec4(0.45000000f , 0.55000000f , 0.45000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.25000000f));
					GreenRubberMaterial   = Load("greenrubber.mtl",   &MaterialArgs(glm::vec4(0.000000f , 0.050000f , 0.000000f , 1.0f),glm::vec4(0.400000f , 0.50000000f , 0.40000000f , 1.0f),glm::vec4(0.04000000f , 0.70000000f , 0.04000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.07812500f));
					JadeMaterial          = Load("jade.mtl",          &MaterialArgs(glm::vec4(0.135000f , 0.222500f , 0.157500f , 1.0f),glm::vec4(0.540000f , 0.89000000f , 0.63000000f , 1.0f),glm::vec4(0.31622800f , 0.31622800f , 0.31622800f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.10000000f));
					ObsidianMaterial      = Load("obsidian.mtl",      &MaterialArgs(glm::vec4(0.053750f , 0.050000f , 0.066250f , 1.0f),glm::vec4(0.182750f , 0.17000000f , 0.22525000f , 1.0f),glm::vec4(0.33274100f , 0.32863400f , 0.34643500f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.30000000f));
					PearlMaterial         = Load("pearl.mtl",         &MaterialArgs(glm::vec4(0.250000f , 0.207250f , 0.207250f , 1.0f),glm::vec4(1.000000f , 0.82900000f , 0.82900000f , 1.0f),glm::vec4(0.29664800f , 0.29664800f , 0.29664800f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.08800000f));
					RedPlasticMaterial    = Load("redplastic.mtl",    &MaterialArgs(glm::vec4(0.000000f , 0.000000f , 0.000000f , 1.0f),glm::vec4(0.500000f , 0.00000000f , 0.00000000f , 1.0f),glm::vec4(0.70000000f , 0.60000000f , 0.60000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.25000000f));
					RedRubberMaterial     = Load("redrubber.mtl",     &MaterialArgs(glm::vec4(0.050000f , 0.000000f , 0.000000f , 1.0f),glm::vec4(0.500000f , 0.40000000f , 0.40000000f , 1.0f),glm::vec4(0.70000000f , 0.04000000f , 0.04000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.07812500f));
					RubyMaterial          = Load("ruby.mtl",          &MaterialArgs(glm::vec4(0.174500f , 0.011750f , 0.011750f , 1.0f),glm::vec4(0.614240f , 0.04136000f , 0.04136000f , 1.0f),glm::vec4(0.72781100f , 0.62695900f , 0.62695900f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.60000000f));
					SilverMaterial        = Load("silver.mtl",        &MaterialArgs(glm::vec4(0.192250f , 0.192250f , 0.192250f , 1.0f),glm::vec4(0.507540f , 0.50754000f , 0.50754000f , 1.0f),glm::vec4(0.50827300f , 0.50827300f , 0.50827300f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.40000000f));
					TurquoiseMaterial     = Load("turquoise.mtl",     &MaterialArgs(glm::vec4(0.100000f , 0.187250f , 0.174500f , 1.0f),glm::vec4(0.396000f , 0.74151000f , 0.69102000f , 1.0f),glm::vec4(0.29725400f , 0.30829000f , 0.30667800f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.10000000f));
					WhitePlasticMaterial  = Load("whiteplastic.mtl",  &MaterialArgs(glm::vec4(0.000000f , 0.000000f , 0.000000f , 1.0f),glm::vec4(0.550000f , 0.55000000f , 0.55000000f , 1.0f),glm::vec4(0.70000000f , 0.70000000f , 0.70000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.25000000f));
					WhiteRubberMaterial   = Load("whiterubber.mtl",   &MaterialArgs(glm::vec4(0.050000f , 0.050000f , 0.050000f , 1.0f),glm::vec4(0.500000f , 0.50000000f , 0.50000000f , 1.0f),glm::vec4(0.70000000f , 0.70000000f , 0.70000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.07812500f));
					YellowPlasticMaterial = Load("yellowplastic.mtl", &MaterialArgs(glm::vec4(0.000000f , 0.000000f , 0.000000f , 1.0f),glm::vec4(0.500000f , 0.50000000f , 0.00000000f , 1.0f),glm::vec4(0.60000000f , 0.60000000f , 0.50000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.25000000f));
					YellowRubberMaterial  = Load("yellowrubber.mtl",  &MaterialArgs(glm::vec4(0.050000f , 0.050000f , 0.000000f , 1.0f),glm::vec4(0.500000f , 0.50000000f , 0.40000000f , 1.0f),glm::vec4(0.70000000f , 0.70000000f , 0.04000000f , 1.0f),glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),00.07812500f));

					Log.Out("Material Manager", "*Materials Initted*");

				}

				//---------------------------------------------------------------------
				// ctor / dtor

				MaterialStore(const std::string &name, unsigned int flags = VERBOSE) : vml::AssetStore<GlMaterial>(name, flags)
				{
					DebugMaterial         = nullptr;
					BlackPlasticMaterial  = nullptr;
					BlackRubberMaterial   = nullptr;
					BrassMaterial         = nullptr;
					BronzeMaterial        = nullptr;
					ChromeMaterial        = nullptr;
					CopperMaterial        = nullptr;
					CyanPlasticMaterial   = nullptr;
					CyanRubberMaterial    = nullptr;
					EmraldMaterial        = nullptr;
					GoldMaterial          = nullptr;
					GreenPlasticMaterial  = nullptr;
					GreenRubberMaterial   = nullptr;
					JadeMaterial          = nullptr;
					ObsidianMaterial      = nullptr;
					PearlMaterial         = nullptr;
					RedPlasticMaterial    = nullptr;
					RedRubberMaterial     = nullptr;
					RubyMaterial          = nullptr;
					SilverMaterial        = nullptr;
					TurquoiseMaterial     = nullptr;
					WhitePlasticMaterial  = nullptr;
					WhiteRubberMaterial   = nullptr;
					YellowPlasticMaterial = nullptr;
					YellowRubberMaterial  = nullptr;

				}

				~MaterialStore()
				{
				}
		};

	} // end of glmaterials namespace

} // end of vml namespace
