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

#include <vml\engine.h>

////////////////////////////////////////////////////////////////////////////////////////////
// declare global host platform specific classes 

namespace vml
{
	os::Timer		Timer;			 // timing class
}

////////////////////////////////////////////////////////////////////////////////////////////
// declare global classes used by the engine

namespace vml
{
	vml::os::Logger		Log;		 // logging class
	vml::os::Paths		Paths;		 // class for path handling
	vml::os::SystemInfo SystemInfo;  // cpu info class
	CMain				Main;		 // main system class
	GLApplication		GlWindow;	 // glwindow
}

/////////////////////////////////////////////////////////////////////////////////////////
// stb image implementation

#define STB_IMAGE_IMPLEMENTATION
#define STBI_FAILURE_USERMSG
#include <vml\libs\stb\stb_image.h>

//////////////////////////////////////////////////////////////////////////////////////////////////////////
// initialise stores

namespace vml
{
		
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	// stores

	vml::meshes::MeshStore							 *MeshStore			= nullptr;
	vml::views::ViewStore							 *ViewStore			= nullptr;
	vml::skyboxes::SkyBoxStore						 *SkyBoxStore		= nullptr; 
	vml::textures::TextureStore						 *TextureStore		= nullptr;
	vml::shaders::ShaderStore						 *ShaderStore		= nullptr;
	vml::glmaterials::MaterialStore					 *MaterialStore     = nullptr;
//	vml::fonts::FontStore						     *FontStore		    = nullptr;

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	// managers

	vml::objects::ObjectManager							*ObjectManager		 			 = nullptr;			
	vml::overlays::OverlaysRender						*OverlaysManager				 = nullptr;
	vml::overlays::TexturedParticleEmitter			    *TexturedSparkEmitter			 = nullptr;
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	// debug rendering

	vml::CDebugRender								 DebugRender; 

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
// initialise static counters

namespace vml
{

	namespace objects
	{
		// how many times has been an object instantiated 

		unsigned int Object3d::ObjectInstanceCounter = 0;
	}

}

