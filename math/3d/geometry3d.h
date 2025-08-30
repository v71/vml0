#pragma once

///////////////////////////////////////////////////////////////////////////
// minimum translation vector

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{
			struct MTV
			{
				glm::vec3 Normal									= glm::vec3(0, 0, 0);
				glm::vec3 P0										= glm::vec3(0, 0, 0);
				glm::vec3 P1										= glm::vec3(0, 0, 0);
				glm::vec3 P2										= glm::vec3(0, 0, 0);
				float     Distance									= 0.f;
				bool	  HasContactPoints							= false;
				glm::vec3 ContactPoint								= glm::vec3(0, 0, 0);
				glm::vec3 SurfaceNormal								= glm::vec3(0, 0, 0);
				vml::geo3d::collisions::EllipsoidCollider *Collider = nullptr;
			};
		} // end of collisions namespace
	} // end of geo3d namespace
} // end of vml namespace


///////////////////////////////////////////////////////////////////////////////////////
//
// sphere functions
//

// vml::geo3d::metrics::CartesianToSpherical(const glm::vec3 &p, float &rho, float &phi, float &theta)
// vml::geo3d::metrics::SphericalToCartesian(glm::vec3 &p, float rho, float phi, float theta)
// vml::geo3d::distances::ClosestSpherePointToTriangle(const glm::vec3 &p, const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c)
// vml::geo3d::collisions::SphereVsSphereCollision(const glm::vec3 &pos1, float radius1, const glm::vec3 &pos2, float radius2, vml::geo3d::collisions::MTV &mtv)
// vml::geo3d::intersections::SphereVsSphere(const glm::vec3 &pos1, float radius1, const glm::vec3 &pos2, float radius2)
// vml::geo3d::intersections::SphereVsRay(const glm::vec3 &center, float radius,const glm::vec3 &start, const glm::vec3 &end,glm::vec3 &p, glm::vec3 &q)

#include <vml\math\3d\sphere.h>
#include <vml\math\3d\spheredistances.h>
#include <vml\math\3d\sphereintersections.h>
#include <vml\math\3d\spherecollisions.h>

///////////////////////////////////////////////////////////////////////////////////////
//
// axis aligned bounding box functions
//

#include <vml\math\3d\aabbox.h>
#include <vml\math\3d\aabboxdistances.h>
#include <vml\math\3d\aaboxintersections.h>

///////////////////////////////////////////////////////////////////////////
//
// axis oriented bounding box functions
//

#include <vml\math\3d\aoboxcollisions.h>
#include <vml\math\3d\aobboxdistances.h>
#include <vml\math\3d\aobboxintersections.h>

////////////////////////////////////////////////////////////////////////////////////////////////////
//
// triangles
//

#include <vml\math\3d\triangles.h>
#include <vml\math\3d\triangledistances.h>
#include <vml\math\3d\trianglesintersections.h>
#include <vml\math\3d\trianglecollisions.h>

////////////////////////////////////////////////////////////////////////////////////////////////////
// planes

namespace vml
{
	namespace math
	{
		namespace geo3d
		{
					   					   
			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, polygon is defined as an array
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, const glm::vec3 &n, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;

				size_t sourcepts = pverts.size();

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = (pverts[s1].x - p0.x)*n.x + (pverts[s1].y - p0.y)*n.y + (pverts[s1].z - p0.z)*n.z;
					c2 = (pverts[s2].x - p0.x)*n.x + (pverts[s2].y - p0.y)*n.y + (pverts[s2].z - p0.z)*n.z;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					//  line is out

					//	if (flag == 0x0){}

					//  line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = n.x * (pverts[s2].x - pverts[s1].x) + n.y * (pverts[s2].y - pverts[s1].y) + n.z * (pverts[s2].z - pverts[s1].z);

						if (denom > -eps && denom < eps)
							denom = eps;

						num = n.x * (pverts[s1].x - p0.x) + n.y * (pverts[s1].y - p0.y) + n.z * (pverts[s1].z - p0.z);

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = n.x * (pverts[s2].x - pverts[s1].x) + n.y * (pverts[s2].y - pverts[s1].y) + n.z * (pverts[s2].z - pverts[s1].z);

						if (denom > -eps && denom < eps)
							denom = eps;

						num = n.x * (pverts[s1].x - p0.x) + n.y * (pverts[s1].y - p0.y) + n.z * (pverts[s1].z - p0.z);

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}
				
			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, whose normal is ( -1,0,0 )
			// polygon is defined as an array
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstLeftPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;

				size_t sourcepts = pverts.size();

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = p0.x - pverts[s1].x;
					c2 = p0.x - pverts[s2].x;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					// line is out

					// if (flag == 0x0){}

					// line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = pverts[s1].x - pverts[s2].x;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = p0.x - pverts[s1].x;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);
						
						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = pverts[s1].x - pverts[s2].x;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = p0.x - pverts[s1].x;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}


			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, whose normal is ( 0,-1,0 )
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstBottomPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;

				size_t sourcepts = pverts.size();

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = p0.y - pverts[s1].y;
					c2 = p0.y - pverts[s2].y;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					// line is out

					// if (flag == 0x0){}

					// line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = pverts[s1].y - pverts[s2].y;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = p0.y - pverts[s1].y;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = pverts[s1].y - pverts[s2].y;

						if (denom > -eps && denom < eps)
							denom = vml::math::EPSILON;

						num = p0.y - pverts[s1].y;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}


			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, whose normal is ( 0,0,-1)
			// polygon is defined as an array
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstBackPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;

				size_t sourcepts = pverts.size();

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = p0.z - pverts[s1].z;
					c2 = p0.z - pverts[s2].z;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					// line is out

					// if (flag == 0x0){}

					// line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = pverts[s1].z - pverts[s2].z;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = p0.z - pverts[s1].z;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = pverts[s1].z - pverts[s2].z;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = p0.z - pverts[s1].z;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}
			
			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, whose normal is (1,0,0)
			// polygon is defined as an array
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise
			// this functions clips also texture coords

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstRightPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;
				
				size_t sourcepts = pverts.size();

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = pverts[s1].x - p0.x;
					c2 = pverts[s2].x - p0.x;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					// line is out

					// if (flag == 0x0){}

					// line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = pverts[s2].x - pverts[s1].x;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = pverts[s1].x - p0.x;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = pverts[s2].x - pverts[s1].x;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = pverts[s1].x - p0.x;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}
			
			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, whose normal is ( 0,1,0)
			// polygon is defined as an array
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstTopPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;

				size_t sourcepts = pverts.size();

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = pverts[s1].y - p0.y;
					c2 = pverts[s2].y - p0.y;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					// line is out

					// if (flag == 0x0){}

					// line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = pverts[s2].y - pverts[s1].y;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = pverts[s1].y - p0.y;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = pverts[s2].y - pverts[s1].y;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = pverts[s1].y - p0.y;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}

			///////////////////////////////////////////////////////////////////////////////////////////
			// Clips a convex polygon against a plane, whose normal is ( 0,0,1)
			// polygon is defined as an array
			// of sequential vertices in clockwise order
			// if polygon is not convex, incorrect results might arise

			static const std::vector<glm::vec3> ClipConvexPolygonAgainstFrontPlane(const std::vector<glm::vec3> &pverts, const glm::vec3 &p0, float eps = vml::math::EPSILON)
			{
				size_t s1, s2;
				float c1, c2;
				unsigned int flag;
				float u, num, denom;
				std::vector<glm::vec3> Points;

				size_t sourcepts = pverts.size();

				// TO DO : check if polygon is at zero distance from the plane

				for (s1 = 0; s1<sourcepts; s1++)
				{
					s2 = (s1 + 1) % sourcepts;

					c1 = pverts[s1].z - p0.z;
					c2 = pverts[s2].z - p0.z;

					flag = (c1 < 0) << 0 | (c2 < 0) << 1;

					// line is out

					// if (flag == 0x0){}

					// line is intersecting coming in

					if (flag == 0x1)
					{

						// computes intersection point

						denom = pverts[s2].z - pverts[s1].z;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = pverts[s1].z - p0.z;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pverts[s1]);

						Points.emplace_back(pi);

					}

					// line is intersecting coming out

					if (flag == 0x2)
					{
						// computes intersection point

						denom = pverts[s2].z - pverts[s1].z;

						if (denom > -eps && denom < eps)
							denom = eps;

						num = pverts[s1].z - p0.z;

						u = -num / denom;

						// Get the intersection point.

						glm::vec3 pi = pverts[s1] + u*(pverts[s2] - pverts[s1]);

						// if you need to have text coords or any other vertex attrib, uncomment these lines

						// glm::vec2 ti=tcoords[s1] + u * ( tcoords[s2]-tcoords[s1] );
						// glm::vec4 ci=rgbcoords[s1] + u * ( rgbcoords[s2]-rgbcoords[s1] );

						Points.emplace_back(pi);

					}

					// line is in

					if (flag == 0x3)
					{
						Points.emplace_back(pverts[s1]);
					}

				}

				return Points;
			}

			///////////////////////////////////////////////////////////////////////////////////////////
			// clips a triangle against an axis aligned bounding box

			static const std::vector<glm::vec3> ClipTriangleAgainstAABB(const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				// if triangle is entirely inside the bounding box, then exit

				if ((p0.x >= bmin.x && p0.x <= bmax.x) && (p0.y >= bmin.y && p0.y <= bmax.y) && (p0.z >= bmin.z && p0.z <= bmax.z))
				{
					if ((p1.x >= bmin.x && p1.x <= bmax.x) && (p1.y >= bmin.y && p1.y <= bmax.y) && (p1.z >= bmin.z && p1.z <= bmax.z))
					{
						if ((p2.x >= bmin.x && p2.x <= bmax.x) && (p2.y >= bmin.y && p2.y <= bmax.y) && (p2.z >= bmin.z && p2.z <= bmax.z))
						{
							return std::vector<glm::vec3>{p0, p1, p2};
						}
					}
				}

				// else triangle is intersectiing

				std::vector<glm::vec3> SourcePoints = { p0,p1,p2 };
				std::vector<glm::vec3> DestPoints;

				// clip triangle cyclically until all planes have been intersected

				DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstLeftPlane(SourcePoints, bmin);
				SourcePoints = DestPoints;
				DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstBottomPlane(SourcePoints, bmin);
				SourcePoints = DestPoints;
				DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstBackPlane(SourcePoints, bmin);
				SourcePoints = DestPoints;
				DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstRightPlane(SourcePoints, bmax);
				SourcePoints = DestPoints;
				DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstTopPlane(SourcePoints, bmax);
				SourcePoints = DestPoints;
				DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstFrontPlane(SourcePoints, bmax);

				// return the destination vertices in clockwise order

				return DestPoints;
			}

		}
	}
}

namespace vml
{
	namespace math
	{
		namespace geo3d
		{

			namespace triangles
			{

				///////////////////////////////////////////////////////////////////////////////////////////////
				
				class TriangleCollider
				{

					private:

						// -------------------------------------------------------------------------------------

						static bool SegmentIntersectsOrInUnitTriangle(const glm::vec3 &p1, const glm::vec3 &p2)
						{

							if (((p1.x + p1.y < 1.0f) && (p1.x > 0.0f) && (p1.y > 0.0f)) ||
								((p2.x + p2.y < 1.0f) && (p2.x > 0.0f) && (p2.y > 0.0f)))
							{
								return true;
							}
							else
							{
								if ((p1.x * p2.x) < 0.0f)
								{

									float y_c = ((p1.y < p2.y) ? p1.y : p2.y) +
												std::abs(p1.y - p2.y) *
												std::abs((p1.y < p2.y) ? p1.x : p2.x) /
												std::abs(p1.x - p2.x);

									if ((y_c < 1.0f) && (y_c > 0.0f))
									{

										return true;
									}

								}

								if ((p1.y * p2.y) < 0.0f)
								{

									float x_c = ((p1.x < p2.x) ? p1.x : p2.x) +
												std::abs(p1.x - p2.x) *
												std::abs((p1.x < p2.x) ? p1.y : p2.y) /
												std::abs(p1.y - p2.y);

									if ((x_c < 1.0f) && (x_c > 0.0f))
									{
										return true;
									}
								}
							}

							return false;
						}

						// -------------------------------------------------------------------------------------
						//returns point where segment [p1, p2] intersects xy

						static glm::vec3 IntersectXY(const glm::vec3 &p1, const glm::vec3 &p2)
						{
							return glm::vec3(p1.x + (p2.x - p1.x) * std::fabs(p1.z) / (std::fabs(p1.z) + std::fabs(p2.z)),
											 p1.y + (p2.y - p1.y) * std::fabs(p1.z) / (std::fabs(p1.z) + std::fabs(p2.z)),
											 0.0f);
						}

						// -------------------------------------------------------------------------------------
						//checks if triangle in oxy intersects unit triangle in oxy

						static bool TriangleInPlane(const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
													const glm::vec3 &t2p1, const glm::vec3 &t2p2, const glm::vec3 &t2p3,
													const glm::vec3 &rvp1, const glm::vec3 &rvp2, const glm::vec3 &rvp3,
													float eps = vml::math::EPSILON)
						{

							if (SegmentIntersectsOrInUnitTriangle(t2p1, t2p2) ||
								SegmentIntersectsOrInUnitTriangle(t2p2, t2p3) ||
								SegmentIntersectsOrInUnitTriangle(t2p1, t2p3))
							{
								return true;
							}

							// move triangle to triangle origin

							glm::vec3 v, w;

							v = rvp2 - rvp1;
							w = rvp3 - rvp1;

							//compute normal 

							glm::vec3 n = glm::vec3(v.y * w.z - v.z * w.y,
													v.z * w.x - v.x * w.z,
													v.x * w.y - v.y * w.x);

							// inverse matrix 

							float d = v.x * w.y * n.z + w.x * n.y + v.z + v.z * v.y * w.z +
									 -n.x * w.z * v.z - n.y * w.z * v.x - n.z * w.x * v.y;

							if (d > -eps && d < eps) d = eps;

							float invd = 1.0f / d;

							float A00 =  (w.y * n.z - n.y * w.z) * invd;
							float A10 = -(v.y * n.z - n.y * v.z) * invd;
							float A20 =  (v.y * w.z - w.y * v.z) * invd;

							float A01 = -(w.x * n.z - n.x * w.z) * invd;
							float A11 =  (v.x * n.z - n.x * v.z) * invd;
							float A21 = -(v.x * w.z - w.x * v.z) * invd;

							float A02 =  (w.x * n.y - n.x * w.y) * invd;
							float A12 = -(v.x * n.y - n.x * v.y) * invd;
							float A22 =  (v.x * w.y - w.x * v.y) * invd;

							v = p1 - rvp1;

							glm::vec3 t3p1(A00 * v.x + A01 * v.y + A02 * v.z,
										   A10 * v.x + A11 * v.y + A12 * v.z,
										   A20 * v.x + A21 * v.y + A22 * v.z);

							return ((t3p1.x + t3p1.y < 1.0f + eps) && (t3p1.x > -eps) && (t3p1.y > -eps));
						}

						// -------------------------------------------------------------------------------------
						//checks if point in oxy intersects unit triangle in oxy

						static bool PointInPlane(const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3, float eps = vml::math::EPSILON)
						{
							glm::vec3 p;

							if (p1.z > -eps && p1.z < eps) p = p1;
							if (p2.z > -eps && p2.z < eps) p = p2;
							if (p3.z > -eps && p3.z < eps) p = p3;

							return ((p.x + p.y < 1.0f + eps) && (p.x > -eps) && (p.y > -eps));
						}

						// -------------------------------------------------------------------------------------
						//checks if segment in oxy intersects unit triangle in o-xy

						static bool SegmentInPlane(const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3)
						{

							glm::vec3 a, b;

							if (p1.z * p2.z > 0)
							{
								a = IntersectXY(p1, p3);		// p3
								b = IntersectXY(p2, p3);
							}
							else if (p1.z * p3.z > 0)
							{
								a = IntersectXY(p1, p2);
								b = IntersectXY(p3, p2);		// p2
							}
							else
							{
								a = IntersectXY(p2, p1);
								b = IntersectXY(p3, p1);		// p1
							}

							return SegmentIntersectsOrInUnitTriangle(a, b);
						}

					public:

						// -------------------------------------------------------------------------------------

						static bool IsIntersecting(const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
												   const glm::vec3 &rvp1, const glm::vec3 &rvp2, const glm::vec3 &rvp3,
												   float eps = vml::math::EPSILON)
						{

							//move the first triangle (p1) to (0, 0, 0)

							glm::vec3 u, v, w;

							v = p2 - p1;
							w = p3 - p1;

							//compute normal

							glm::vec3 n = glm::vec3(v.y * w.z - v.z * w.y,
													v.z * w.x - v.x * w.z,
													v.x * w.y - v.y * w.x);

							//A makes first triangle unit triangle in plane oxy

							float d = v.x * w.y * n.z + w.x * n.y + v.z + v.z * v.y * w.z +
									 -n.x * w.z * v.z - n.y * w.z * v.x - n.z * w.x * v.y;

							float invd = 1.0f / d;

							float A00 =  (w.y * n.z - n.y * w.z) * invd;
							float A10 = -(v.y * n.z - n.y * v.z) * invd;
							float A20 =  (v.y * w.z - w.y * v.z) * invd;

							float A01 = -(w.x * n.z - n.x * w.z) * invd;
							float A11 =  (v.x * n.z - n.x * v.z) * invd;
							float A21 = -(v.x * w.z - w.x * v.z) * invd;

							float A02 =  (w.x * n.y - n.x * w.y) * invd;
							float A12 = -(v.x * n.y - n.x * v.y) * invd;
							float A22 =  (v.x * w.y - w.x * v.y) * invd;

							//move the second one equally

							u = rvp1 - p1;
							v = rvp2 - p1;
							w = rvp3 - p1;

							glm::vec3 t2p1(A00 * u.x + A01 * u.y + A02 * u.z,
										   A10 * u.x + A11 * u.y + A12 * u.z,
										   A20 * u.x + A21 * u.y + A22 * u.z);

							glm::vec3 t2p2(A00 * v.x + A01 * v.y + A02 * v.z,
										   A10 * v.x + A11 * v.y + A12 * v.z,
										   A20 * v.x + A21 * v.y + A22 * v.z);

							glm::vec3 t2p3(A00 * w.x + A01 * w.y + A02 * w.z,
										   A10 * w.x + A11 * w.y + A12 * w.z,
										   A20 * w.x + A21 * w.y + A22 * w.z);

							//now we need to check if second triangle intersects unit triangle

							float zcoords0 = t2p1.z;
							float zcoords1 = t2p2.z;
							float zcoords2 = t2p3.z;

							if (zcoords0 > zcoords1)
							{
								float temp = zcoords0;
								zcoords0 = zcoords1;
								zcoords1 = temp;
							}

							if (zcoords0 > zcoords2)
							{
								float temp = zcoords0;
								zcoords0 = zcoords2;
								zcoords2 = temp;

							}

							if (zcoords1 > zcoords2)
							{
								float temp = zcoords1;
								zcoords1 = zcoords2;
								zcoords2 = temp;
							}

							if (zcoords0 > 0 || zcoords2 < 0)
							{
								return false;
							}
							else if (zcoords0 - zcoords2 > -eps && zcoords0 - zcoords2 < eps)
							{
								//case with triangle in plane oxy

								return TriangleInPlane( p1, p2, p3,
														t2p1, t2p2, t2p3,
														rvp1, rvp2, rvp3 );

							}
							else if ((zcoords0 > -eps && zcoords0 < eps) ||
									 (zcoords2 > -eps && zcoords2 < eps))
							{
								//case with dot in unit triangle

								return PointInPlane( t2p1, t2p2, t2p3 );
							}
							else
							{
								//case with segment in plane oxy

								return SegmentInPlane( t2p1, t2p2, t2p3 );
							}
						}

						// ---------------------------------------------------------
						// ctor / dtor

						TriangleCollider(const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3)
						{
						}

						~TriangleCollider()
						{
						}

				};
				
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////
// various functions waiting to be promoted and refactored
/*
Vector3 Math::calculateTriTangent(const Vector3& position1, const Vector3& position2,const Vector3& position3,
								  float u1, float v1, float u2, float v2, float u3, float v3)
{
	Vector3 side0 = position1 - position2;
	Vector3 side1 = position3 - position1;

	// Calculate face normal

	Vector3 normal = side1.cross(side0);
	normal.normalize();

	// Now we use a formula to calculate the tangent.

	float deltaV0 = v1 - v2;
	float deltaV1 = v3 - v1;
	Vector3 tangent = deltaV1 * side0 - deltaV0 * side1;
	tangent.normalize();

	// Calculate binormal

	float deltaU0 = u1 - u2;
	float deltaU1 = u3 - u1;
	Vector3 binormal = deltaU1 * side0 - deltaU0 * side1;
	binormal.normalize();

	// Now, we take the cross product of the tangents to get a vector which
	// should point in the same direction as our normal calculated above.
	// If it points in the opposite direction (the dot product between the
	// normals is less than zero), then we need to reverse the s and t tangents.
	// This is because the triangle has been mirrored when going from tangent
	// space to object space,reverse tangents if necessary.

	Vector3 tangentCross = tangent.cross(binormal);

	if (tangentCross.dot(normal) < 0.0f)
	{
		tangent = -tangent;
		binormal = -binormal;
	}

	return tangent;
}

template<typename T>
T clamp(T val, T minVal, T maxVal)
{
	return min(max(val, minVal), maxVal);
}

template<typename T>
T sqr(T val)
{
	return val*val;
}

template<typename T>
T cube(T val)
{
	return val*val*val;
}

template<typename T>
T lerp(T a, T b, T ratio)
{
	return a*(T(1) - ratio) + b*ratio;
}

template<typename ElementType, unsigned Size>
Vec<ElementType, Size> lerp(const Vec<ElementType, Size> &a, const Vec<ElementType, Size> &b, ElementType ratio)
{
	return a*(ElementType(1) - ratio) + b*ratio;
}

template<typename T>
T smoothStep(T edge0, T edge1, T x) 
{
	x = clamp((x - edge0)/(edge1 - edge0), T(0), T(1));
	return x*x*(T(3) - T(2)*x);
}

template <typename T> int sgn(T val) 
{
	return (T(0) < val) - (val < T(0));
}

static float SphericalDistance(float lat0, float long0, float lat1, float long1, float r)
{
	float  latSin = std::sin(( lat1 -  lat0)*0.5f);
	float longSin = std::sin((long1 - long0)*0.5f);
	return 2.0f*r*std::asin(std::sqrt(latSin*latSin + std::cos(lat0)*std::cos(lat1)*longSin*longSin));
}
/*

// Converts from cartesian to barycentric coordinates
XMFLOAT3 CartesianToBarycentric(float x, float y, const XMFLOAT2& pos1, const XMFLOAT2& pos2, const XMFLOAT2& pos3)
{
    float r1 = (pos2.y - pos3.y) * (x - pos3.x) + (pos3.x - pos2.x) * (y - pos3.y);
    r1 /= (pos2.y - pos3.y) * (pos1.x - pos3.x) + (pos3.x - pos2.x) * (pos1.y - pos3.y);
    float r2 = (pos3.y - pos1.y) * (x - pos3.x) + (pos1.x - pos3.x) * (y - pos3.y);
    r2 /= (pos3.y - pos1.y) * (pos2.x - pos3.x) + (pos1.x - pos3.x) * (pos2.y - pos3.y);
    float r3 = 1.0f - r1 - r2;
    return XMFLOAT3(r1, r2, r3);
}

// Converts from barycentric to cartesian coordinates
XMFLOAT2 BarycentricToCartesian(const XMFLOAT3& r, const XMFLOAT2& pos1, const XMFLOAT2& pos2, const XMFLOAT2& pos3)
{
    float x = r.x * pos1.x + r.y * pos2.x + r.z * pos3.x;
    float y = r.x * pos1.y + r.y * pos2.y + r.z * pos3.y;
    return XMFLOAT2(x, y);
}

// Converts from barycentric to cartesian coordinates
XMVECTOR BarycentricToCartesian(const XMFLOAT3& r, FXMVECTOR pos1, FXMVECTOR pos2, FXMVECTOR pos3)
{
    XMVECTOR rvec;
    rvec = XMVectorScale(pos1, r.x);
    rvec += XMVectorScale(pos2, r.y);
    rvec += XMVectorScale(pos3, r.z);
    return rvec;
}

// Returns true if the given barycentric coordinate is in the triangle
BOOL PointIsInTriangle(const XMFLOAT3& r, float epsilon)
{
    float minr = 0.0f - epsilon;
    float maxr = 1.0f + epsilon;

    if(r.x < minr || r.x > maxr)
        return false;

    if(r.y < minr || r.y > maxr)
        return false;

    if(r.z < minr || r.z > maxr)
        return false;

    float rsum = r.x + r.y + r.z;
    return rsum >= minr && rsum <= maxr;
}

#define EPSILON 0.000001

#define CROSS(dest, v1, v2){                 \
          dest[0] = v1[1] * v2[2] - v1[2] * v2[1]; \
          dest[1] = v1[2] * v2[0] - v1[0] * v2[2]; \
          dest[2] = v1[0] * v2[1] - v1[1] * v2[0];}

#define DOT(v1, v2) (v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2])

#define SUB(dest, v1, v2){       \
          dest[0] = v1[0] - v2[0]; \
          dest[1] = v1[1] - v2[1]; \
          dest[2] = v1[2] - v2[2];}

// * A function for creating a rotation matrix that rotates a vector called
// * "from" into another vector called "to".
// * Input : from[3], to[3] which both must be *normalized* non-zero vectors
// * Output: mtx[3][3] -- a 3x3 matrix in colum-major form
// * Authors: Tomas Möller, John Hughes
// *          "Efficiently Building a Matrix to Rotate One Vector to Another"
// *          Journal of Graphics Tools, 4(4):1-4, 1999

void fromToRotation(float from[3], float to[3], float mtx[3][3]) 
{
  float v[3];
  float e, h, f;

  CROSS(v, from, to);
  e = DOT(from, to);
  f = (e < 0)? -e:e;
  if (f > 1.0 - EPSILON)     // "from" and "to"-vector almost parallel 
  {
    float u[3], v[3]; // temporary storage vectors 
    float x[3];       // vector most nearly orthogonal to "from" 
    float c1, c2, c3; // coefficients for later use 
    int i, j;

    x[0] = (from[0] > 0.0)? from[0] : -from[0];
    x[1] = (from[1] > 0.0)? from[1] : -from[1];
    x[2] = (from[2] > 0.0)? from[2] : -from[2];

    if (x[0] < x[1])
    {
      if (x[0] < x[2])
      {
        x[0] = 1.0; x[1] = x[2] = 0.0;
      }
      else
      {
        x[2] = 1.0; x[0] = x[1] = 0.0;
      }
    }
    else
    {
      if (x[1] < x[2])
      {
        x[1] = 1.0; x[0] = x[2] = 0.0;
      }
      else
      {
        x[2] = 1.0; x[0] = x[1] = 0.0;
      }
    }

    u[0] = x[0] - from[0]; u[1] = x[1] - from[1]; u[2] = x[2] - from[2];
    v[0] = x[0] - to[0];   v[1] = x[1] - to[1];   v[2] = x[2] - to[2];

    c1 = 2.0 / DOT(u, u);
    c2 = 2.0 / DOT(v, v);
    c3 = c1 * c2  * DOT(u, v);

    for (i = 0; i < 3; i++) {
      for (j = 0; j < 3; j++) {
        mtx[i][j] =  - c1 * u[i] * u[j]
                     - c2 * v[i] * v[j]
                     + c3 * v[i] * u[j];
      }
      mtx[i][i] += 1.0;
    }
  }
  else  // the most common case, unless "from"="to", or "from"=-"to" 
  {
#if 0
    // unoptimized version - a good compiler will optimize this. 
    // h = (1.0 - e)/DOT(v, v); old code 

	h = 1.0/(1.0 + e);      // optimization by Gottfried Chen 
    mtx[0][0] = e + h * v[0] * v[0];
    mtx[0][1] = h * v[0] * v[1] - v[2];
    mtx[0][2] = h * v[0] * v[2] + v[1];

    mtx[1][0] = h * v[0] * v[1] + v[2];
    mtx[1][1] = e + h * v[1] * v[1];
    mtx[1][2] = h * v[1] * v[2] - v[0];

    mtx[2][0] = h * v[0] * v[2] - v[1];
    mtx[2][1] = h * v[1] * v[2] + v[0];
    mtx[2][2] = e + h * v[2] * v[2];
#else
    /* ...otherwise use this hand optimized version (9 mults less) 
    float hvx, hvz, hvxy, hvxz, hvyz;
    /* h = (1.0 - e)/DOT(v, v); old code 
    h = 1.0/(1.0 + e);      /* optimization by Gottfried Chen 
    hvx = h * v[0];
    hvz = h * v[2];
    hvxy = hvx * v[1];
    hvxz = hvx * v[2];
    hvyz = hvz * v[1];
    mtx[0][0] = e + hvx * v[0];
    mtx[0][1] = hvxy - v[2];
    mtx[0][2] = hvxz + v[1];

    mtx[1][0] = hvxy + v[2];
    mtx[1][1] = e + h * v[1] * v[1];
    mtx[1][2] = hvyz - v[0];

    mtx[2][0] = hvxz - v[1];
    mtx[2][1] = hvyz + v[0];
    mtx[2][2] = e + hvz * v[2];
#endif
  }
}

//////////////////////////////////////////////////////////////////////////
//  Calculate the line segment PaPb that is the shortest route between
//  two lines P1P2 and P3P4. Calculate also the values of mua and mub where
//  Pa = P1 + mua (P2 - P1)
//  Pb = P3 + mub (P4 - P3)
//  Return FALSE if no solution exists.

template < class T >
bool LineLineIntersect( Vec3f &p1, Vec3f &p2,Vec3f &p3,Vec3f &p4,
					    Vec3f *pa,Vec3f *pb,
					    T *mua, T *mub )
{

   Vec3f p13;
   Vec3f p43;
   Vec3f p21;
   T d1343;
   T d4321;
   T d1321;
   T d4343;
   T d2121;
   T numer;
   T denom;

   p13 = p1-p3;

   p43 = p4-p3;

   if ( fabs(p43[0])< __EPSILON && fabs(p43[1])< __EPSILON && fabs(p43[2])< __EPSILON )
      return( false );
  
   p21 = p2-p1;

   if ( fabs(p21[0])< __EPSILON && fabs(p21[1])< __EPSILON && fabs(p21[2])< __EPSILON )
      return(false);

   d1343 = p13[0] * p43[0] + p13[1] * p43[1] + p13[2] * p43[2];
   d4321 = p43[0] * p21[0] + p43[1] * p21[1] + p43[2] * p21[2];
   d1321 = p13[0] * p21[0] + p13[1] * p21[1] + p13[2] * p21[2];
   d4343 = p43[0] * p43[0] + p43[1] * p43[1] + p43[2] * p43[2];
   d2121 = p21[0] * p21[0] + p21[1] * p21[1] + p21[2] * p21[2];

   denom = d2121 * d4343 - d4321 * d4321;

   if ( fabs(denom) < __EPSILON )
      return(false);

   numer = d1343 * d4321 - d1321 * d4343;

   *mua = numer / denom;
   *mub = ( d1343 + d4321 * (*mua) ) / d4343;

   *pa = p1 + (*mua) * p21;
   *pb = p3 + (*mub) * p43;

   return( true );
}

*/

