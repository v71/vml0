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

	namespace textures
	{

		class TextureStore : public vml::AssetStore<Texture>
		{

			public:

				
				//---------------------------------------------------------------------
				// add new texture

				Texture *Load(const std::string &screenname, void *args = nullptr)
				{
					return vml::AssetStore<Texture>::Load( Paths.GetDir("textures\\") + vml::strings::StringUtils::TrimAndLower(screenname), args );
				}
				
				//---------------------------------------------------------------------
				// unloads texture
				
				bool UnLoad(const std::string &screenname)
				{
					return vml::AssetStore<Texture>::UnLoad(screenname);
				}
				
				//---------------------------------------------------------------------
				// cache materials

				void Init()
				{
					Log.Out("Texture Manager", "*Initting Textures*");
				}

				//---------------------------------------------------------------------
				// ctor / dtor

				TextureStore(const std::string &name, unsigned int flags = VERBOSE) : vml::AssetStore<Texture>(name, flags)
				{
				}

				~TextureStore()
				{
				}
		};

	} // end of texture namespace

} // end of vml namespace
