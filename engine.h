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

////////////////////////////////////////////////////////////////////
//  minimal libraries needed

//////////////////////////////////////////////////////////////////////////////////////////
// common types

#include <vml\os\common.h>
namespace vml { extern vml::os::SystemInfo SystemInfo; }

//////////////////////////////////////////////////////////////////////////////////////////
// strings

#include <vml2.0\strings\stringconverter.h>
#include <vml2.0\strings\stringutils.h>
#include <vml2.0\strings\stringpath.h>
#include <vml2.0\strings\stringformat.h>
//#include <vml2.0\strings\stringlexer.h>
//#include <vml2.0\strings\stringexpressionparser.h>
//#include <vml2.0\strings\stringparser.h>

//////////////////////////////////////////////////////////////////////////////////////////
// math utils

#include <vml\math\mathutils.h>

//////////////////////////////////////////////////////////////////////////////////////////
// Declare global classes for engine logic

#include <vml\utils\logger.h>
namespace vml { extern vml::os::Logger Log;  }				
#include <vml2.0\os\timer.h>
namespace vml { extern vml::os::Timer Timer; }
#include <vml\utils\paths.h>
namespace vml { extern vml::os::Paths Paths; }

//////////////////////////////////////////////////////////////////////////////////////////
// resource manager

#include <vml\assetstore\assetstore.h>

/////////////////////////////////////////////////////////////////////////////////////////
// rendering classes

#include <c:\vml\opengl\glwindow.h>
namespace vml { extern GLApplication GlWindow; }

//////////////////////////////////////////////////////////////////////////////////////////////////
// key handle for detecting single keypress ,hopefully this will
// be included in some new glfw version one day or another

static char glfkeyOnce[GLFW_KEY_LAST + 1] = { 0 };
#define glfwGetKeyOnce(WINDOW, KEY) \
(glfwGetKey(WINDOW, KEY) ? \
(glfkeyOnce[KEY] ? false : (glfkeyOnce[KEY] = true)) : \
(glfkeyOnce[KEY] = false))

/////////////////////////////////////////////////////////////////////////////////////////
// shaders

#include <c:\vml\shaders\shader.h>
#include <c:\vml\shaders\shaderstore.h>
namespace vml { extern vml::shaders::ShaderStore *ShaderStore; }
#include <c:\vml\shaders\material.h>
#include <c:\vml\shaders\materialstore.h>
namespace vml { extern vml::glmaterials::MaterialStore *MaterialStore; }

/////////////////////////////////////////////////////////////////////////////////////////
// light types

#include <vml\opengl\lighttypes.h>

/////////////////////////////////////////////////////////////////////////////////////////
// view

#include <vml\view\view.h>
#include <vml\view\viewstore.h>
namespace vml { extern vml::views::ViewStore *ViewStore; }

/////////////////////////////////////////////////////////////////////////////////////////
// texture 

#include <vml\libs\stb\stb_image.h>
#include <vml\texture\texture.h>
#include <vml\texture\texturestore.h>
namespace vml { extern vml::textures::TextureStore *TextureStore; }

/////////////////////////////////////////////////////////////////////////////////////////
// static sky boxes

#include <vml\texture\skybox.h>
#include <vml\texture\skyboxstore.h>
namespace vml { extern vml::skyboxes::SkyBoxStore *SkyBoxStore; }

/////////////////////////////////////////////////////////////////////////////////////////
// meshes

#include <vml\mesh\mesh.h>
#include <vml\mesh\meshbuilder.h>
#include <vml\mesh\meshstore.h>
namespace vml { extern vml::meshes::MeshStore *MeshStore; }
#include <vml\math\3d\force.h>
#include <vml\mesh\model.h>

// 3d math
#include <vml\mesh\spherecollider.h>
#include <vml\mesh\aabboxcollider.h>
#include <vml\math\3d\geometry3d.h>
#include <vml\math\3d\approximatedellipsoid.h>

#include <vml\mesh\object.h>
#include <vml\view\frustum3d.h>
#include <vml\mesh\objectmanager.h>

namespace vml { extern vml::objects::ObjectManager *ObjectManager; }

/////////////////////////////////////////////////////////////////////////////////////////
// debug rendering

#include <vml\opengl\debugrendering\debugrendering.h>
namespace vml { extern vml::CDebugRender  DebugRender; }

/////////////////////////////////////////////////////////////////////////////////////////
// fonts

//#include <vml\opengl\font.h>
//#include <vml\opengl\fontstore.h>
//namespace vml { extern vml::fonts::FontStore *FontStore; }

/////////////////////////////////////////////////////////////////////////////////////////
// overlays

#include <vml\opengl\overlays.h>
#include <vml\opengl\sparks.h>
#include <vml\opengl\texturedquadfan.h>
#include <vml\opengl\overlaymanager.h>
namespace vml { extern vml::overlays::OverlaysRender *OverlaysManager; }
namespace vml { extern vml::overlays::TexturedParticleEmitter *TexturedSparkEmitter; }

/////////////////////////////////////////////////////////////////////////////////////////
// main system

#include <vml\os\os.h>
namespace vml { extern CMain Main; }

//////////////////////////////////////////////////////////////////////////////////////////
// shared pointers

namespace vml { typedef vml::views::View*		        ViewPtr;	 }
namespace vml { typedef vml::meshes::Mesh3d*	        MeshPtr;	 }
namespace vml { typedef vml::models::Model3d*	        Model3dPtr;  }
namespace vml { typedef vml::objects::Object3d*         Object3dPtr; }
namespace vml { typedef vml::glmaterials::GlMaterial*   MaterialPtr; }

