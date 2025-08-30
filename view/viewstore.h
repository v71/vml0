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

	namespace views
	{
		class ViewStore : public vml::AssetStore<View>
		{
			public:

				// -----------------------------------------------------------------
				// inits manager

				void Init()
				{
					Log.Out("View Manager", "*Initting Views*");
				}

				// -----------------------------------------------------------------
				//

				View* Load( const std::string screenname,
							const float nearclippingplane,
							const float farclippingplane,
							const float fov,
							const glm::vec3 &position,
							const glm::vec3 &angles,
							const float translationspeed,
							const float rotationspeed,
							const unsigned int flags)
				{
					return vml::AssetStore<View>::Load( vml::Paths.GetDir("views\\") + vml::strings::StringUtils::TrimAndLower(screenname),
														&ViewArgs( nearclippingplane,
															       farclippingplane,
																   fov,
																   glm::vec3(position[0], position[1], position[2]),
																   glm::vec3(angles[0], angles[1], angles[2]),
																   translationspeed,
															 	   rotationspeed,
														 		   flags ) );

				}

				//---------------------------------------------------------------------
				// unloads material
				
				bool UnLoad(const std::string& screenname)
				{
					return vml::AssetStore<View>::UnLoad(screenname);
				}
				
				//---------------------------------------------------------------------
				// ctor / dtor

				ViewStore(const std::string& name, unsigned int flags = VERBOSE) : vml::AssetStore<View>(name, flags)
				{
				}

				~ViewStore()
				{
				}

		};

	} // end of views namespace

} // end of vml namespace
