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
//	The above copyright notice and this permission notice shall be included in-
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

		///////////////////////////////////////////////////////////////
		// frustum tests class

		namespace frustum3d
		{

				////////////////////////////////////////////////////////////////////////////
				// tests if a point is inside the view frustum, integer return value is used
				// to mantain consistency with the other test functions

				static int TestPoint(const glm::vec4 *Planes, const glm::vec4 &point)
				{
					// cache vertex position

					float x = point.x;
					float y = point.y;
					float z = point.z;

					// performs frustum planes test

					if (Planes[0].x * x + Planes[0].y * y + Planes[0].z * z + Planes[0].w >= 0.0f)
						if (Planes[1].x * x + Planes[1].y * y + Planes[1].z * z + Planes[1].w >= 0.0f)
							if (Planes[2].x * x + Planes[2].y * y + Planes[2].z * z + Planes[2].w >= 0.0f)
								if (Planes[3].x * x + Planes[3].y * y + Planes[3].z * z + Planes[3].w >= 0.0f)
									if (Planes[4].x * x + Planes[4].y * y + Planes[4].z * z + Planes[4].w >= 0.0f)
										if (Planes[5].x * x + Planes[5].y * y + Planes[5].z * z + Planes[5].w >= 0.0f)
											return 1;

					return 0;
				}
				
				////////////////////////////////////////////////////////////////////////////
				// test a model's sphere against frustum

				static int TestSphere(const glm::vec4 *Planes, const vml::models::Model3d *Model)
				{

					const glm::vec3 &center = Model->GetPosition();
					float centerx = center.x;
					float centery = center.y;
					float centerz = center.z;
					float r = Model->GetRadius();
					int result = 1;

					float d;

					d = Planes[0].x*centerx + Planes[0].y*centery + Planes[0].z*centerz + Planes[0].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					d = Planes[1].x*centerx + Planes[1].y*centery + Planes[1].z*centerz + Planes[1].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					d = Planes[2].x*centerx + Planes[2].y*centery + Planes[2].z*centerz + Planes[2].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					d = Planes[3].x*centerx + Planes[3].y*centery + Planes[3].z*centerz + Planes[3].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					d = Planes[4].x*centerx + Planes[4].y*centery + Planes[4].z*centerz + Planes[4].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					d = Planes[5].x*centerx + Planes[5].y*centery + Planes[5].z*centerz + Planes[5].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					return result;
				}

				////////////////////////////////////////////////////////////////////////////
				// test an object's sphere against frustum
				// 0 = out, 1 = in , 2 = intersected

				static int TestSphere(const glm::vec4 *Planes, const vml::objects::Object3d *Object)
				{

					const glm::vec3 &center = Object->GetBoundingBoxCenter();

					float centerx = center.x;
					float centery = center.y;
					float centerz = center.z;

					float Radius = Object->GetRadius();

					int result = 1;

					float d;

					d = Planes[0].x*centerx + Planes[0].y*centery + Planes[0].z*centerz + Planes[0].w;

					if (d + Radius < 0.0f) return 0;
					if (d - Radius < 0.0f) result = 2;

					d = Planes[1].x*centerx + Planes[1].y*centery + Planes[1].z*centerz + Planes[1].w;

					if (d + Radius < 0.0f) return 0;
					if (d - Radius < 0.0f) result = 2;

					d = Planes[2].x*centerx + Planes[2].y*centery + Planes[2].z*centerz + Planes[2].w;

					if (d + Radius < 0.0f) return 0;
					if (d - Radius < 0.0f) result = 2;

					d = Planes[3].x*centerx + Planes[3].y*centery + Planes[3].z*centerz + Planes[3].w;

					if (d + Radius < 0.0f) return 0;
					if (d - Radius < 0.0f) result = 2;

					d = Planes[4].x*centerx + Planes[4].y*centery + Planes[4].z*centerz + Planes[4].w;

					if (d + Radius < 0.0f) return 0;
					if (d - Radius < 0.0f) result = 2;

					d = Planes[5].x*centerx + Planes[5].y*centery + Planes[5].z*centerz + Planes[5].w;

					if (d + Radius < 0.0f) return 0;
					if (d - Radius < 0.0f) result = 2;

					return result;

				}
				
				///////////////////////////////////////////////////////////////////////////////////
				// test a models' axis aligned bounding box against the view frustum
				// 0 = out, 1 = in , 2 = intersected

				static int TestAABBox(const glm::vec4 *Planes, const vml::models::Model3d *Model)
				{
					// cache center position

					const glm::vec3 &center = Model->GetBoundingBoxCenter();

					float centerx = center.x;
					float centery = center.y;
					float centerz = center.z;

					// cache half extensions

					const glm::vec3 &extents = Model->GetBoundingBoxHalfExtents();

					float extentsx = extents.x;
					float extentsy = extents.y;
					float extentsz = extents.z;

					// performs frustum planes test

					float d, r;

					int result = 1;

					// left plane

					d = centerx*Planes[0].x + centery*Planes[0].y + centerz*Planes[0].z + Planes[0].w;
					r = extentsx*abs(Planes[0].x) + extentsy*abs(Planes[0].y) + extentsz*abs(Planes[0].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// right plane

					d = centerx*Planes[1].x + centery*Planes[1].y + centerz*Planes[1].z + Planes[1].w;
					r = extentsx*abs(Planes[1].x) + extentsy*abs(Planes[1].y) + extentsz*abs(Planes[1].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// top plane

					d = centerx*Planes[2].x + centery*Planes[2].y + centerz*Planes[2].z + Planes[2].w;
					r = extentsx*abs(Planes[2].x) + extentsy*abs(Planes[2].y) + extentsz*abs(Planes[2].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// bottom plane

					d = centerx*Planes[3].x + centery*Planes[3].y + centerz*Planes[3].z + Planes[3].w;
					r = extentsx*abs(Planes[3].x) + extentsy*abs(Planes[3].y) + extentsz*abs(Planes[3].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// near plane

					d = centerx*Planes[4].x + centery*Planes[4].y + centerz*Planes[4].z + Planes[4].w;
					r = extentsx*abs(Planes[4].x) + extentsy*abs(Planes[4].y) + extentsz*abs(Planes[4].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// far plane

					d = centerx*Planes[5].x + centery*Planes[5].y + centerz*Planes[5].z + Planes[5].w;
					r = extentsx*abs(Planes[5].x) + extentsy*abs(Planes[5].y) + extentsz*abs(Planes[5].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					return result;

				}
				
				///////////////////////////////////////////////////////////////////////////////////
				// test an object's axis aligned bounding box against the view frustum
				// 0 = out, 1 = in , 2 = intersected

				static int TestAABBox(const glm::vec4 *Planes, const vml::objects::Object3d *Object)
				{

					const glm::vec3 &center = Object->GetBoundingBoxCenter();

					// cache center position

					float centerx = center.x;
					float centery = center.y;
					float centerz = center.z;

					// cache half extensions

					const glm::vec3 &extents = Object->GetBoundingBoxHalfExtents();

					float extentsx = extents.x;
					float extentsy = extents.y;
					float extentsz = extents.z;

					// performs frustum planes test

					float d, r;

					int result = 1;

					// left plane

					d = centerx*Planes[0].x + centery*Planes[0].y + centerz*Planes[0].z + Planes[0].w;
					r = extentsx*abs(Planes[0].x) + extentsy*abs(Planes[0].y) + extentsz*abs(Planes[0].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// right plane

					d = centerx*Planes[1].x + centery*Planes[1].y + centerz*Planes[1].z + Planes[1].w;
					r = extentsx*abs(Planes[1].x) + extentsy*abs(Planes[1].y) + extentsz*abs(Planes[1].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// top plane

					d = centerx*Planes[2].x + centery*Planes[2].y + centerz*Planes[2].z + Planes[2].w;
					r = extentsx*abs(Planes[2].x) + extentsy*abs(Planes[2].y) + extentsz*abs(Planes[2].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// bottom plane

					d = centerx*Planes[3].x + centery*Planes[3].y + centerz*Planes[3].z + Planes[3].w;
					r = extentsx*abs(Planes[3].x) + extentsy*abs(Planes[3].y) + extentsz*abs(Planes[3].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// near plane

					d = centerx*Planes[4].x + centery*Planes[4].y + centerz*Planes[4].z + Planes[4].w;
					r = extentsx*abs(Planes[4].x) + extentsy*abs(Planes[4].y) + extentsz*abs(Planes[4].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					// far plane

					d = centerx*Planes[5].x + centery*Planes[5].y + centerz*Planes[5].z + Planes[5].w;
					r = extentsx*abs(Planes[5].x) + extentsy*abs(Planes[5].y) + extentsz*abs(Planes[5].z);

					if (d + r < 0)  return 0;	// out
					if (d - r < 0)	result = 2;	// intersection

					return result;

				}

				///////////////////////////////////////////////////////////////////////////////////
				// test an axis aligned bounding box against the view frustum
				// 0 = out, 1 = in , 2 = intersected

				static int TestAABBox(const glm::vec4 *Planes, const glm::vec3 &center,const glm::vec3 &extents)
				{
					// cache center position

					float centerx = center.x;
					float centery = center.y;
					float centerz = center.z;

					// cache half extensions

					float extentsx = extents.x;
					float extentsy = extents.y;
					float extentsz = extents.z;

					// performs frustum planes test

					float d, r;

					int result = 1;

					// left plane

					d = centerx * Planes[0].x + centery * Planes[0].y + centerz * Planes[0].z + Planes[0].w;
					r = extentsx * abs(Planes[0].x) + extentsy * abs(Planes[0].y) + extentsz * abs(Planes[0].z);

					if (d + r < 0)  return 0;		// out
					if (d - r < 0)	result = 2;	// intersection

					// right plane

					d = centerx * Planes[1].x + centery * Planes[1].y + centerz * Planes[1].z + Planes[1].w;
					r = extentsx * abs(Planes[1].x) + extentsy * abs(Planes[1].y) + extentsz * abs(Planes[1].z);

					if (d + r < 0)  return 0;		// out
					if (d - r < 0)	result = 2;	// intersection

					// top plane

					d = centerx * Planes[2].x + centery * Planes[2].y + centerz * Planes[2].z + Planes[2].w;
					r = extentsx * abs(Planes[2].x) + extentsy * abs(Planes[2].y) + extentsz * abs(Planes[2].z);

					if (d + r < 0)  return 0;		// out
					if (d - r < 0)	result = 2;	// intersection

					// bottom plane

					d = centerx * Planes[3].x + centery * Planes[3].y + centerz * Planes[3].z + Planes[3].w;
					r = extentsx * abs(Planes[3].x) + extentsy * abs(Planes[3].y) + extentsz * abs(Planes[3].z);

					if (d + r < 0)  return 0;		// out
					if (d - r < 0)	result = 2;	// intersection

					// near plane

					d = centerx * Planes[4].x + centery * Planes[4].y + centerz * Planes[4].z + Planes[4].w;
					r = extentsx * abs(Planes[4].x) + extentsy * abs(Planes[4].y) + extentsz * abs(Planes[4].z);

					if (d + r < 0)  return 0;		// out
					if (d - r < 0)	result = 2;	// intersection

					// far plane

					d = centerx * Planes[5].x + centery * Planes[5].y + centerz * Planes[5].z + Planes[5].w;
					r = extentsx * abs(Planes[5].x) + extentsy * abs(Planes[5].y) + extentsz * abs(Planes[5].z);

					if (d + r < 0)  return 0;		// out
					if (d - r < 0)	result = 2;	// intersection

					return result;

				}

		};
	}
}


