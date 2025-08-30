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

	namespace meshes
	{
		
		class MeshStore : public vml::AssetStore<Mesh3d>
		{
			public:
				
				// -----------------------------------------------------------------
				// inits manager

				void Init()
				{
					Log.Out("Mesh Manager", "*Initting Meshes*");
				}

				Mesh3d* Load(const std::string& screenname,void *args)
				{
					return vml::AssetStore<Mesh3d>::Load( vml::Paths.GetDir("meshes\\") + 
														  vml::strings::StringUtils::TrimAndLower(screenname),
						                                  args );
				}
				
				//---------------------------------------------------------------------
				// unloads mesh

				bool UnLoad(const std::string& screenname)
				{
					return vml::AssetStore<Mesh3d>::UnLoad(screenname);
				}
				
				//---------------------------------------------------------------------
				// ctor / dtor

				MeshStore(const std::string& name, unsigned int flags = VERBOSE) : vml::AssetStore<Mesh3d>(name, flags)
				{
				}

				~MeshStore()
				{
				}
				
		};

	} // end of meshes namespace

} // end of vml namespace
