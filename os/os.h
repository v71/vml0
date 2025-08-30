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

		/////////////////////////////////////////////////////////////////////
		// system library , basically containes every other system classes
		// this is the main interface

		////////////////////////////////////////////////////////////////////
		// main system class

		class CMain
		{

			private:

				// -----------------------------------------------------------------------------
				// system bit flags

				static const unsigned int INITTED   =   vml::bits32::BIT0;
	
				// -----------------------------------------------------------------------------
				// copy constructor is private
				// no copies allowed since classes
				// are referenced

				CMain(const CMain &main)
				{
					InternalFlags=0;
					PreferencesFlags=0;
				}

				// -----------------------------------------------------------------------------
				// overload operator = is private
				// no copies allowed since classes
				// are referenced

				CMain &operator = (const CMain &main)
				{
					return *this;
				}
			
				// -----------------------------------------------------------------------------
				// private data

				unsigned int InternalFlags;
				unsigned int PreferencesFlags;

			public:

				// -----------------------------------------------------------------------------
				// public preferences bit flags
				// don't change this bit positions

				static const unsigned int VERBOSE	=	vml::bits32::BIT1;
				static const unsigned int QUIET		=	vml::bits32::BIT2;

				// -----------------------------------------------------------------------------
				// starts engine up and all related components

				bool Init( unsigned int preferencesflags )
				{
					if ( vml::bits32::Get(InternalFlags,INITTED ) )
						vml::os::Error("Cannot restart context before it has not been closed\n");

					// set preferences flags
				
					PreferencesFlags=preferencesflags;
									
					// check if window is at fullscreen or not

					bool verbose=vml::bits32::Get( PreferencesFlags,VERBOSE );
					bool quiet=vml::bits32::Get( PreferencesFlags,QUIET );
			
					if ( ( verbose && quiet ) || ( !verbose && !quiet ) )
						vml::os::Error("Couldn't set up verbose or quiet mode" );
	
					// set system flags

					vml::bits32::SetToFalse(InternalFlags,INITTED );

					// starting up

					// sets columns width
					
					Log.Init("Log.txt");
					Log.SetColumnWidth(1, 24);
					Log.SetColumnWidth(2, 84+32);
					Log.SetColumnWidth(3, 114+32);

					Log.Out("Info","------------------------------------------------------");
					Log.Out("Info","------------------------------------------------------");
					Log.Out("Info","----   This log file is best viewed with a mono   ----");
					Log.Out("Info","----   spaced font ( eg : Courier new )           ----");
					Log.Out("Info","------------------------------------------------------");
					Log.Out("Info","---------------V71Engine revision 6.4-----------------");
					Log.Out("Info","");
					Log.Out("Main", "*Initting main system*");

					//start measuring
			
					vml::SystemInfo.Measure();
					
					// system info 

					// write down in the log
					
					Log.Out("Main", "");
					Log.Out("Main", "*Retrieving system info*");
					Log.Out("Main", "");
					Log.Out("Host", "Vendor :"						, vml::SystemInfo.GetCpuVendorString());
					Log.Out("Host", "CodeName :"					, vml::SystemInfo.GetCpuCodeNameString());
					Log.Out("Host", "Brand :"						, vml::SystemInfo.GetCpuBrandString());
					Log.Out("Host", "VendorId :"					, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetVendorId()));
					Log.Out("Host", "CodeNameId :"					, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCodeNameId()));
					Log.Out("Host", "Stepping :"					, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetStepping()));
					Log.Out("Host", "Family :"						, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetFamily()));
					Log.Out("Host", "Model :"						, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetModel()));
					Log.Out("Host", "CPUMaxFunction :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCPUIdMaxFunction()));
					Log.Out("Host", "Processr Type :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetProcessorType()));
					Log.Out("Host", "Extended Model :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetExtendedModel()));
					Log.Out("Host", "Extended Family :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetExtendedFamily()));
					Log.Out("Host", "Brand Index :"					, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetBrandIndex()));
					Log.Out("Host", "CLFLUSH Cache line size :"		, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCLFLUSHCacheLineSize()));
					Log.Out("Host", "API Physical ID :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetAPICPhysicalID()));
					Log.Out("Host", "Cache line size :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCacheLineSize()));
					Log.Out("Host", "L2 Associativity :"			, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetL2Associativity()));
					Log.Out("Host", "Cache size :"					, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCacheSize()));
					Log.Out("Host", "Physical address :"			, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetPhysicalAddress()));
					Log.Out("Host", "Virtual address :"				, vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetVirtualAddress()));
					Log.Out("Host", "Logical processor(s) number :" , vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetLogicalProcessorsNumber()));
					
					// graphics api

					// write down in the log
					
					Log.Out("Host", "GraphicsAPI : Opengl "+ vml::GlWindow.GetGlFallBackVersionString());
					Log.Out("Main", "");
					Log.Out("Main", "*System info retrieved*");
					Log.Out("Main", "");

					Log.Out("Main", "*Initting performance timer*");
					
					Timer.Init();
					
					Log.Out("Main", "*Performance timer initted*");
					Log.Out("Main", "*Initting paths*");
					
					// drive path settings

					Paths.SetMainDrive("c:\\");
					Paths.SetMainPath("vml\\content\\");
					Paths.AddDir("fonts\\");
					Paths.AddDir("views\\");
					Paths.AddDir("meshes\\");
					Paths.AddDir("shaders\\");
					Paths.AddDir("materials\\");
					Paths.AddDir("textures\\");

					// write down in the log
					
					Log.Out("Main", "Main Drive"			, vml::Paths.GetMainDrive());
					Log.Out("Main", "Main Directory"		, vml::Paths.GetMainDrive() + vml::Paths.GetMainPath());
					Log.Out("Main", "Fonts Directory"		, vml::Paths.GetDir("fonts\\"));
					Log.Out("Main", "Views Directory"		, vml::Paths.GetDir("views\\"));
					Log.Out("Main", "Mesh Directory"		, vml::Paths.GetDir("meshes\\"));
					Log.Out("Main", "Shaders Directory"		, vml::Paths.GetDir("shaders\\"));
					Log.Out("Main", "Materials Directory"	, vml::Paths.GetDir("materials\\"));
					Log.Out("Main", "Textures Directory"	, vml::Paths.GetDir("textures\\"));
					Log.Out("Main", "");
					Log.Out("Main", "*Paths initted*");
						
					// Initialise stores

					Log.Out("Main", "");
					Log.Out("Main", "*Initting Asset stores 6.0*");
					
					ShaderStore	     = new vml::shaders::ShaderStore("ShaderStore");
					MaterialStore    = new vml::glmaterials::MaterialStore("MaterialStore");
					TextureStore     = new vml::textures::TextureStore("TextureStore");
					ViewStore		 = new vml::views::ViewStore("ViewStore");
					SkyBoxStore		 = new vml::skyboxes::SkyBoxStore("SkyBoxStore");
					MeshStore		 = new vml::meshes::MeshStore("MeshStore");
			//		FontStore		 = new vml::fonts::FontStore("FontStore");

					// Initialise stores

					MeshStore->Init();
					ShaderStore->Init();
					MaterialStore->Init();
					TextureStore->Init();
					SkyBoxStore->Init();
					ViewStore->Init();
				//	FontStore->Init();

					// initialise object manager

					Log.Out("Main", "");
					Log.Out("Main", "*Initializing object manager");

					ObjectManager = new vml::objects::ObjectManager();
					ObjectManager->Init();

					// initialise overlays manager

					Log.Out("Main", "");
					Log.Out("Main", "*Initializing overlays manager");

					OverlaysManager = new vml::overlays::OverlaysRender();
					OverlaysManager->Init();

					// initialise spark emitter

					TexturedSparkEmitter = new vml::overlays::TexturedParticleEmitter();
					TexturedSparkEmitter->Init("fa2040\\cleocopter\\cinder7.png");

					// managers initted

					Log.Out("Main", "");
					Log.Out("Main", "*Asset stores 6.0 initted*");

					// set context as started

					vml::bits32::SetToTrue(InternalFlags, INITTED);
					
					Log.Out("Main", "");
					Log.Out("Main", "*Main system initted*");
					
					return true;
				}

				// -------------------------------------------------------------------------------------------------------
				// close the engine and performs shutting down

				bool Close()
				{
					if ( !vml::bits32::Get(InternalFlags,INITTED ) )
						vml::os::Error("Cannot close context before it has not been started\n");

					// log closes by itself in its destructor

					Log.Out("Main", "*Shutting down*");
					
					// delete managers first

					if (ObjectManager) { delete ObjectManager; ObjectManager = nullptr; }
					if (OverlaysManager) { delete OverlaysManager; OverlaysManager = nullptr; }
					if (TexturedSparkEmitter) { delete TexturedSparkEmitter; TexturedSparkEmitter = nullptr; }

					// delete stores

					if (MeshStore) { delete MeshStore; MeshStore = nullptr; }
					if (ViewStore) { delete ViewStore; ViewStore = nullptr;	}
					if (SkyBoxStore) { delete SkyBoxStore; SkyBoxStore = nullptr; }
					if (TextureStore) {	delete TextureStore; TextureStore = nullptr; }
					if (MaterialStore) { delete MaterialStore; MaterialStore = nullptr; }
					if (ShaderStore) { delete ShaderStore; ShaderStore = nullptr; }
					//if (FontStore) { delete FontStore; FontStore= nullptr; }

					// defaults flags

					vml::bits32::SetToFalse(InternalFlags,INITTED );

					// close logger
					
					Log.Close();
					
					return true;
				}

				// -------------------------------------------------------------------------------------------------------
				// query functions

				unsigned int GetSystemFlags()	   const { return InternalFlags; }
				unsigned int GetPreferencesFlags() const { return PreferencesFlags; }
				bool IsContextStarted()			   const { return bits32::Get(InternalFlags,INITTED ); }

				// -------------------------------------------------------------------------------------------------------
				// ctor / dtor

				CMain()
				{
					InternalFlags=0;
					PreferencesFlags=0;
				}

				~CMain()
				{
				}

			};
}


