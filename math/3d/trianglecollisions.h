#pragma once

////////////////////////////////////////////////////////////////////////

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{

			/////////////////////////////////////////////////////////////////////
			// collision between a spehre and a triangle

			static bool TriangleSphereCollision(const glm::vec3 &p, float radius, 
				                                const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c, 
				                                const glm::vec3 &n,vml::geo3d::collisions::MTV &mtv,
												const float eps= vml::math::EPSILON)
			{
				// clean mtv data struct

				mtv.Distance         = 0.0f;
				mtv.Normal           = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal    = glm::vec3(0, 0, 0);
				mtv.ContactPoint     = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				glm::vec3 q = vml::geo3d::distances::ClosestSpherePointToTriangle(p, a, b, c);

				glm::vec3 dir = p - q;

				float magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

				if (magnitude < eps)
					return 0;

				if (magnitude < radius*radius)
				{
					mtv.Distance = (radius - magnitude)*1.01f;

					magnitude = 1.0f/sqrtf(magnitude);

					mtv.Normal.x = dir.x*magnitude;
					mtv.Normal.y = dir.y*magnitude;
					mtv.Normal.z = dir.z*magnitude;

					mtv.SurfaceNormal    = n;
					mtv.ContactPoint     = q;
					mtv.HasContactPoints = true;

					return 1;
				}

				return 0;
			}

		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{
			
			///////////////////////////////////////////

			static int TriangleEllipsoidCollision( const glm::vec3 &pos,
												   const glm::vec3 &right,
												   const glm::vec3 &up,
												   const glm::vec3 &fwd,
												   const glm::vec3 &ellipsoidradius,
												   const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2,
												   const glm::vec3 &surfacenormal,
												   vml::geo3d::collisions::MTV &mtv,
												   const float eps = vml::math::EPSILON)
			{
				// clean mtv

				mtv.Distance		 = 0.0f;
				mtv.Normal           = glm::vec3(0, 0, 0);
				mtv.ContactPoint     = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal	 = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;
				
				// extract rotation matrix
				// we need only the rotational part
				// thus the matrix is multiplied by the inverse
				// scaling factors, also the matrix is 
				// scaled by the ellipsoid half sizes

				float halfxradius = 0.5f * ellipsoidradius.x;
				float halfyradius = 0.5f * ellipsoidradius.y;
				float halfzradius = 0.5f * ellipsoidradius.z;

				// scale parent matrix

				float M00 = right.x  * halfxradius;
				float M01 = right.y  * halfxradius;
				float M02 = right.z  * halfxradius;

				float M10 = up.x     * halfyradius;
				float M11 = up.y     * halfyradius;
				float M12 = up.z     * halfyradius;

				float M20 = fwd.x    * halfzradius;
				float M21 = fwd.y    * halfzradius;
				float M22 = fwd.z    * halfzradius;

				// ellipsodi extremal points

				// glm::vec3 qa = glm::vec3( M00 + mptr[12], M01 + mptr[13], M02 + mptr[14]);
				// glm::vec3 qb = glm::vec3( M10 + mptr[12], M11 + mptr[13], M12 + mptr[14]);
				// glm::vec3 qc = glm::vec3( M20 + mptr[12], M21 + mptr[13], M22 + mptr[14]);

				// invert rotational matrix 
				// so the ellipsoid is noa a 1 radius sphere

				float det = M00 * M11 * M22 - M00 * M21 * M12 +
							M10 * M21 * M02 - M10 * M01 * M22 +
							M20 * M01 * M12 - M20 * M11 * M02;

				det = 1.0f / det;

				float Invmm00 = (M11 * M22 - M21 * M12) * det;
				float Invmm01 = (M20 * M12 - M10 * M22) * det;
				float Invmm02 = (M10 * M21 - M20 * M11) * det;

				float Invmm10 = (M21 * M02 - M01 * M22) * det;
				float Invmm11 = (M00 * M22 - M20 * M02) * det;
				float Invmm12 = (M20 * M01 - M00 * M21) * det;

				float Invmm20 = (M01 * M12 - M02 * M11) * det;
				float Invmm21 = (M10 * M02 - M00 * M12) * det;
				float Invmm22 = (M00 * M11 - M10 * M01) * det;

				// map triangle vertices to sphere space

				glm::vec3 ta((p0.x - pos.x)*Invmm00 + (p0.y - pos.y)*Invmm01 + (p0.z - pos.z)*Invmm02,
							 (p0.x - pos.x)*Invmm10 + (p0.y - pos.y)*Invmm11 + (p0.z - pos.z)*Invmm12,
							 (p0.x - pos.x)*Invmm20 + (p0.y - pos.y)*Invmm21 + (p0.z - pos.z)*Invmm22);

				glm::vec3 tb((p1.x - pos.x)*Invmm00 + (p1.y - pos.y)*Invmm01 + (p1.z - pos.z)*Invmm02,
							 (p1.x - pos.x)*Invmm10 + (p1.y - pos.y)*Invmm11 + (p1.z - pos.z)*Invmm12,
							 (p1.x - pos.x)*Invmm20 + (p1.y - pos.y)*Invmm21 + (p1.z - pos.z)*Invmm22);

				glm::vec3 tc((p2.x - pos.x)*Invmm00 + (p2.y - pos.y)*Invmm01 + (p2.z - pos.z)*Invmm02,
							 (p2.x - pos.x)*Invmm10 + (p2.y - pos.y)*Invmm11 + (p2.z - pos.z)*Invmm12,
							 (p2.x - pos.x)*Invmm20 + (p2.y - pos.y)*Invmm21 + (p2.z - pos.z)*Invmm22);

				// find the triangle closest point to 1 radius sphere

				glm::vec3 contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), ta, tb, tc);

				// check if there is intersection

				float dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist > -eps && dist < eps)
					return 0;

				if (dist < 1 + eps)
				{

					dist = 1.0f / sqrtf(dist);

					glm::vec3 dir((contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1-dist),
								  (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1-dist),
								  (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1-dist));

					float magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

					if (magnitude > -vml::math::EPSILON && magnitude < vml::math::EPSILON)
						return 0;

					// penetration distance
										
					magnitude = sqrtf(magnitude);
					mtv.Distance = magnitude * 1.01f;

					// direction pointing out of sphere center

					magnitude = 1.0f / magnitude;
					dir.x *= magnitude;
					dir.y *= magnitude;
					dir.z *= magnitude;
					mtv.Normal			 = dir;								
					
					// surface normal of contact

					mtv.SurfaceNormal    = surfacenormal;

					// unmap contact point

					mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + pos.x;
					mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + pos.y;
					mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + pos.z;

					mtv.HasContactPoints = true;
					
					return 1;
				}

				return 0;
			}

		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace


	////////////////////////////////////////////////////////////////////////////////

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{

			static int AOBBoxVsEllipsoid2(vml::views::View *view,
										  const glm::vec3 &p0,
										  const glm::vec3 &p1,
										  const glm::vec3 &p2,
										  const glm::vec3 &p3,
										  const glm::vec3 &p4,
										  const glm::vec3 &p5,
										  const glm::vec3 &p6,
										  const glm::vec3 &p7,
										  const glm::vec3 &s,
										  const glm::vec3 &right,
										  const glm::vec3 &up,
										  const glm::vec3 &fwd,
										  const glm::vec3 &ellipsoidradius,
										  vml::geo3d::collisions::MTV &mtv,
										  const float eps = vml::math::EPSILON)
			{

				glm::vec3 vup    = glm::normalize(p0 - p4);
				glm::vec3 vright = glm::normalize(p1 - p0);
				glm::vec3 vfwd   = glm::normalize(p3 - p0);

				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p0, p1, p2,     vup, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p0, p2, p3,     vup, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p4, p5, p6,    -vup, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p4, p6, p7,    -vup, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p1, p5, p6,  vright, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p1, p6, p2,  vright, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p4, p0, p3, -vright, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p4, p3, p7, -vright, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p3, p2, p6,     fwd, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p3, p6, p7,     fwd, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p1, p5, p4,    -fwd, mtv))  return 1;
				if (vml::geo3d::collisions::TriangleEllipsoidCollision(s, right, up, fwd, ellipsoidradius, p1, p4, p0,    -fwd, mtv))  return 1;

				return 0;

			}

		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{
			
			/////////////////////////////////////////////////////////////////
			// test collision between an oriented bounding box
			// and an ellipsoid , decomposing the box
			// int 12 triangles and testing each, early outing
			// when any one of them is hit by hte eelipsodi

			static int AOBBoxVsEllipsoid(vml::views::View *view,
										 const glm::vec3 &p0,
										 const glm::vec3 &p1,
										 const glm::vec3 &p2,
										 const glm::vec3 &p3,
										 const glm::vec3 &p4,
										 const glm::vec3 &p5,
										 const glm::vec3 &p6,
										 const glm::vec3 &p7,
										 const glm::vec3 &s,
										 const glm::vec3 &right,
										 const glm::vec3 &up,
										 const glm::vec3 &fwd,
										 const glm::vec3 &ellipsoidradius,
										 vml::geo3d::collisions::MTV &mtv,
										 const float eps = vml::math::EPSILON)
			{
				
				float denum;
				float dist;
				float magnitude;
				glm::vec3 contactpoint;
				glm::vec3 dir;

				// compute oriented bounding box axis vector

				glm::vec3 bright = -(p1 - p0);
				glm::vec3 bup    = -(p3 - p0);
				glm::vec3 bfwd   = -(p4 - p0);

				denum = sqrtf(bright.x*bright.x + bright.y*bright.y + bright.z*bright.z);
				if (denum > -eps && denum < eps) denum = eps;
				denum = 1.0f / denum;

				bright.x *= denum;
				bright.y *= denum;
				bright.z *= denum;

				denum = sqrtf(bup.x*bup.x + bup.y*bup.y + bup.z*bup.z);
				if (denum > -eps && denum < eps) denum = eps;
				denum = 1.0f / denum;

				bup.x *= denum;
				bup.y *= denum;
				bup.z *= denum;

				denum = sqrtf(bfwd.x*bfwd.x + bfwd.y*bfwd.y + bfwd.z*bfwd.z);
				if (denum > -eps && denum < eps) denum = eps;
				denum = 1.0f / denum;

				bfwd.x *= denum;
				bfwd.y *= denum;
				bfwd.z *= denum;

				glm::vec3 n0 = bright;
				glm::vec3 n1 = bup;
				glm::vec3 n2 = bfwd;

				// extract rotation matrix
				// we need only the rotational part
				// thus the matrix is multiplied by the inverse
				// scaling factors, also the matrix is 
				// scaled by the ellipsoid half sizes

				float halfxradius = 0.5f * ellipsoidradius.x;
				float halfyradius = 0.5f * ellipsoidradius.y;
				float halfzradius = 0.5f * ellipsoidradius.z;

				// scale parent matrix

				float M00 = right.x  * halfxradius;
				float M01 = right.y  * halfxradius;
				float M02 = right.z  * halfxradius;

				float M10 = up.x     * halfyradius;
				float M11 = up.y     * halfyradius;
				float M12 = up.z     * halfyradius;

				float M20 = fwd.x    * halfzradius;
				float M21 = fwd.y    * halfzradius;
				float M22 = fwd.z    * halfzradius;

				// ellipsodi extremal points

				// glm::vec3 qa = glm::vec3( M00 + mptr[12], M01 + mptr[13], M02 + mptr[14]);
				// glm::vec3 qb = glm::vec3( M10 + mptr[12], M11 + mptr[13], M12 + mptr[14]);
				// glm::vec3 qc = glm::vec3( M20 + mptr[12], M21 + mptr[13], M22 + mptr[14]);

				// invert rotational matrix 
				// so the ellipsoid is noa a 1 radius sphere

				float det = M00 * M11 * M22 - M00 * M21 * M12 +
							M10 * M21 * M02 - M10 * M01 * M22 +
							M20 * M01 * M12 - M20 * M11 * M02;

				det = 1.0f / det;

				float Invmm00 = (M11 * M22 - M21 * M12) * det;
				float Invmm01 = (M20 * M12 - M10 * M22) * det;
				float Invmm02 = (M10 * M21 - M20 * M11) * det;
				float Invmm10 = (M21 * M02 - M01 * M22) * det;
				float Invmm11 = (M00 * M22 - M20 * M02) * det;
				float Invmm12 = (M20 * M01 - M00 * M21) * det;
				float Invmm20 = (M01 * M12 - M02 * M11) * det;
				float Invmm21 = (M10 * M02 - M00 * M12) * det;
				float Invmm22 = (M00 * M11 - M10 * M01) * det;

				glm::vec3 t0((p0.x - s.x)*Invmm00 + (p0.y - s.y)*Invmm01 + (p0.z - s.z)*Invmm02,
							(p0.x - s.x)*Invmm10 + (p0.y - s.y)*Invmm11 + (p0.z - s.z)*Invmm12,
							(p0.x - s.x)*Invmm20 + (p0.y - s.y)*Invmm21 + (p0.z - s.z)*Invmm22);

				glm::vec3 t1((p1.x - s.x)*Invmm00 + (p1.y - s.y)*Invmm01 + (p1.z - s.z)*Invmm02,
							(p1.x - s.x)*Invmm10 + (p1.y - s.y)*Invmm11 + (p1.z - s.z)*Invmm12,
							(p1.x - s.x)*Invmm20 + (p1.y - s.y)*Invmm21 + (p1.z - s.z)*Invmm22);

				glm::vec3 t2((p2.x - s.x)*Invmm00 + (p2.y - s.y)*Invmm01 + (p2.z - s.z)*Invmm02,
							(p2.x - s.x)*Invmm10 + (p2.y - s.y)*Invmm11 + (p2.z - s.z)*Invmm12,
							(p2.x - s.x)*Invmm20 + (p2.y - s.y)*Invmm21 + (p2.z - s.z)*Invmm22);

				glm::vec3 t3((p3.x - s.x)*Invmm00 + (p3.y - s.y)*Invmm01 + (p3.z - s.z)*Invmm02,
							(p3.x - s.x)*Invmm10 + (p3.y - s.y)*Invmm11 + (p3.z - s.z)*Invmm12,
							(p3.x - s.x)*Invmm20 + (p3.y - s.y)*Invmm21 + (p3.z - s.z)*Invmm22);

				glm::vec3 t4((p4.x - s.x)*Invmm00 + (p4.y - s.y)*Invmm01 + (p4.z - s.z)*Invmm02,
							(p4.x - s.x)*Invmm10 + (p4.y - s.y)*Invmm11 + (p4.z - s.z)*Invmm12,
							(p4.x - s.x)*Invmm20 + (p4.y - s.y)*Invmm21 + (p4.z - s.z)*Invmm22);

				glm::vec3 t5((p5.x - s.x)*Invmm00 + (p5.y - s.y)*Invmm01 + (p5.z - s.z)*Invmm02,
							(p5.x - s.x)*Invmm10 + (p5.y - s.y)*Invmm11 + (p5.z - s.z)*Invmm12,
							(p5.x - s.x)*Invmm20 + (p5.y - s.y)*Invmm21 + (p5.z - s.z)*Invmm22);

				glm::vec3 t6((p6.x - s.x)*Invmm00 + (p6.y - s.y)*Invmm01 + (p6.z - s.z)*Invmm02,
							(p6.x - s.x)*Invmm10 + (p6.y - s.y)*Invmm11 + (p6.z - s.z)*Invmm12,
							(p6.x - s.x)*Invmm20 + (p6.y - s.y)*Invmm21 + (p6.z - s.z)*Invmm22);

				glm::vec3 t7((p7.x - s.x)*Invmm00 + (p7.y - s.y)*Invmm01 + (p7.z - s.z)*Invmm02,
							(p7.x - s.x)*Invmm10 + (p7.y - s.y)*Invmm11 + (p7.z - s.z)*Invmm12,
							(p7.x - s.x)*Invmm20 + (p7.y - s.y)*Invmm21 + (p7.z - s.z)*Invmm22);
				
				// back face

			//	vml::DebugRender.DrawArrow(p1, p1 + bfwd*10.0f , vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p0, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p1, vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(p3, vml::colors::Blue, view);	
			
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t0, t1, t3);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{

					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = bfwd;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				//	vml::DebugRender.DrawArrow(p1, p1 + bfwd*10.0f , vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p1, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p3, vml::colors::Green, view);
				//	vml::DebugRender.DrawPoint(p2, vml::colors::Blue, view);
				
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t1, t3, t2);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = bfwd;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				// front face

			//	vml::DebugRender.DrawArrow(p4, p4 - bfwd*10.0f , vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p4, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p5, vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(p7, vml::colors::Blue, view);
				
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t4, t5, t7);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = -bfwd;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				//	vml::DebugRender.DrawArrow(p5, p5 - bfwd * 10.0f, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p5, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p7, vml::colors::Green, view);
				//	vml::DebugRender.DrawPoint(p6, vml::colors::Blue, view);
				
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t5, t7, t6);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = -bfwd;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				// right face

			//	vml::DebugRender.DrawArrow(p1, p1 - bright * 10.0f, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p1, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p2, vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(p6, vml::colors::Blue, view);
				
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t1, t2, t6);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = -bright;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}
				//	vml::DebugRender.DrawArrow(p1, p1 - bright * 10.0f, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p1, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p6, vml::colors::Green, view);
				//	vml::DebugRender.DrawPoint(p5, vml::colors::Blue, view);
				
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t1, t6, t5);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = -bright;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				// left face

			//	vml::DebugRender.DrawArrow(p0, p0 + bright * 10.0f, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p0, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p4, vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(p7, vml::colors::Blue, view);

				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t0, t4, t7);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = bright;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				//	vml::DebugRender.DrawArrow(p0, p0 + bright * 10.0f, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p0, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p7, vml::colors::Green, view);
				//	vml::DebugRender.DrawPoint(p3, vml::colors::Blue, view);

					// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t0, t7, t3);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = bright;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				// top face

			//	vml::DebugRender.DrawArrow(p3, p3 - bup * 10.0f, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p3, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p7, vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(p2, vml::colors::Blue, view);

				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t3, t7, t2);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = -bup;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				//	vml::DebugRender.DrawArrow(p2, p2 - bup * 10.0f, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p2, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p7, vml::colors::Green, view);
				//	vml::DebugRender.DrawPoint(p6, vml::colors::Blue, view);

					// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t2, t7, t6);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = -bup;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				// bottom face

			//	vml::DebugRender.DrawArrow(p0, p0 + bup * 10.0f, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p0, vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(p4, vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(p1, vml::colors::Blue, view);

				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t0, t4, t1);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = bup;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}

				//	vml::DebugRender.DrawArrow(p1, p1 + bup * 10.0f, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p1, vml::colors::Red, view);
				//	vml::DebugRender.DrawPoint(p4, vml::colors::Green, view);
				//	vml::DebugRender.DrawPoint(p5, vml::colors::Blue, view);

					// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// find the triangle closest point to 1 radius sphere

				contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), t1, t4, t5);

				dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

				if (dist < -eps || dist > eps)
				{
					if (dist < 1 + eps)
					{
						dist = 1.0f / sqrtf(dist);

						// find the triangle closest point to 1 radius sphere

						dir.x = (contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist);
						dir.y = (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist);
						dir.z = (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist);

						magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

						if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
						{
							// penetration distance

							magnitude = sqrtf(magnitude);

							mtv.Distance = magnitude * 1.01f;

							// direction pointing out of sphere center

							magnitude = 1.0f / magnitude;

							dir.x *= magnitude;
							dir.y *= magnitude;
							dir.z *= magnitude;

							mtv.Normal = dir;

							// surface normal of contact

							mtv.SurfaceNormal = bup;

							// unmap contact point

							mtv.ContactPoint.x = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + s.x;
							mtv.ContactPoint.y = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + s.y;
							mtv.ContactPoint.z = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + s.z;

							mtv.HasContactPoints = true;

							return 1;

						}
					}
				}
				
				return 0;
			}
			
		}	
		
		//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace

///////////////////////////////////////////////////////////////////
/*
namespace vml
{
	namespace geo3d
	{
		namespace aoboxes
		{

			class BoxSpace
			{

				private:

					glm::vec3        A, B, C, D;
					glm::vec3        E, F, G, H;
					glm::vec3        BMin;
					glm::vec3        BMax;
					glm::vec3        BoundingBoxExtents;
					glm::vec3        BoundingBoxHalfExtents;
					float            M00, M01, M02;
					float            M10, M11, M12;
					float            M20, M21, M22;
					float            Invmm00, Invmm01, Invmm02;
					float            Invmm10, Invmm11, Invmm12;
					float            Invmm20, Invmm21, Invmm22;
					float            Radius;
					const float     *Mptr;
					const glm::vec3 *Aobb;

				public:

					// ----------------------------------------------

					void MakeBoxSpace(const vml::models::Model3d *model)
					{

						Aobb = model->GetOrientedBoundingBox();

						Mptr = glm::value_ptr(model->GetM());

						M00 = Mptr[0]; M01 = Mptr[1]; M02 = Mptr[2];
						M10 = Mptr[4]; M11 = Mptr[5]; M12 = Mptr[6];
						M20 = Mptr[8]; M21 = Mptr[9]; M22 = Mptr[10];

						float det = M00 * M11 * M22 - M00 * M21 * M12 +
									M10 * M21 * M02 - M10 * M01 * M22 +
									M20 * M01 * M12 - M20 * M11 * M02;

						det = 1.0f / det;

						Invmm00 = (M11 * M22 - M21 * M12) * det;
						Invmm01 = (M20 * M12 - M10 * M22) * det;
						Invmm02 = (M10 * M21 - M20 * M11) * det;

						Invmm10 = (M21 * M02 - M01 * M22) * det;
						Invmm11 = (M00 * M22 - M20 * M02) * det;
						Invmm12 = (M20 * M01 - M00 * M21) * det;

						Invmm20 = (M01 * M12 - M02 * M11) * det;
						Invmm21 = (M10 * M02 - M00 * M12) * det;
						Invmm22 = (M00 * M11 - M10 * M01) * det;

						A.x = (Aobb[0].x - Mptr[12])*Invmm00 + (Aobb[0].y - Mptr[13])*Invmm01 + (Aobb[0].z - Mptr[14])*Invmm02;
						A.y = (Aobb[0].x - Mptr[12])*Invmm10 + (Aobb[0].y - Mptr[13])*Invmm11 + (Aobb[0].z - Mptr[14])*Invmm12;
						A.z = (Aobb[0].x - Mptr[12])*Invmm20 + (Aobb[0].y - Mptr[13])*Invmm21 + (Aobb[0].z - Mptr[14])*Invmm22;

						B.x = (Aobb[1].x - Mptr[12])*Invmm00 + (Aobb[1].y - Mptr[13])*Invmm01 + (Aobb[1].z - Mptr[14])*Invmm02;
						B.y = (Aobb[1].x - Mptr[12])*Invmm10 + (Aobb[1].y - Mptr[13])*Invmm11 + (Aobb[1].z - Mptr[14])*Invmm12;
						B.z = (Aobb[1].x - Mptr[12])*Invmm20 + (Aobb[1].y - Mptr[13])*Invmm21 + (Aobb[1].z - Mptr[14])*Invmm22;

						C.x = (Aobb[2].x - Mptr[12])*Invmm00 + (Aobb[2].y - Mptr[13])*Invmm01 + (Aobb[2].z - Mptr[14])*Invmm02;
						C.y = (Aobb[2].x - Mptr[12])*Invmm10 + (Aobb[2].y - Mptr[13])*Invmm11 + (Aobb[2].z - Mptr[14])*Invmm12;
						C.z = (Aobb[2].x - Mptr[12])*Invmm20 + (Aobb[2].y - Mptr[13])*Invmm21 + (Aobb[2].z - Mptr[14])*Invmm22;

						D.x = (Aobb[3].x - Mptr[12])*Invmm00 + (Aobb[3].y - Mptr[13])*Invmm01 + (Aobb[3].z - Mptr[14])*Invmm02;
						D.y = (Aobb[3].x - Mptr[12])*Invmm10 + (Aobb[3].y - Mptr[13])*Invmm11 + (Aobb[3].z - Mptr[14])*Invmm12;
						D.z = (Aobb[3].x - Mptr[12])*Invmm20 + (Aobb[3].y - Mptr[13])*Invmm21 + (Aobb[3].z - Mptr[14])*Invmm22;

						E.x = (Aobb[4].x - Mptr[12])*Invmm00 + (Aobb[4].y - Mptr[13])*Invmm01 + (Aobb[4].z - Mptr[14])*Invmm02;
						E.y = (Aobb[4].x - Mptr[12])*Invmm10 + (Aobb[4].y - Mptr[13])*Invmm11 + (Aobb[4].z - Mptr[14])*Invmm12;
						E.z = (Aobb[4].x - Mptr[12])*Invmm20 + (Aobb[4].y - Mptr[13])*Invmm21 + (Aobb[4].z - Mptr[14])*Invmm22;

						F.x = (Aobb[5].x - Mptr[12])*Invmm00 + (Aobb[5].y - Mptr[13])*Invmm01 + (Aobb[5].z - Mptr[14])*Invmm02;
						F.y = (Aobb[5].x - Mptr[12])*Invmm10 + (Aobb[5].y - Mptr[13])*Invmm11 + (Aobb[5].z - Mptr[14])*Invmm12;
						F.z = (Aobb[5].x - Mptr[12])*Invmm20 + (Aobb[5].y - Mptr[13])*Invmm21 + (Aobb[5].z - Mptr[14])*Invmm22;

						G.x = (Aobb[6].x - Mptr[12])*Invmm00 + (Aobb[6].y - Mptr[13])*Invmm01 + (Aobb[6].z - Mptr[14])*Invmm02;
						G.y = (Aobb[6].x - Mptr[12])*Invmm10 + (Aobb[6].y - Mptr[13])*Invmm11 + (Aobb[6].z - Mptr[14])*Invmm12;
						G.z = (Aobb[6].x - Mptr[12])*Invmm20 + (Aobb[6].y - Mptr[13])*Invmm21 + (Aobb[6].z - Mptr[14])*Invmm22;

						H.x = (Aobb[7].x - Mptr[12])*Invmm00 + (Aobb[7].y - Mptr[13])*Invmm01 + (Aobb[7].z - Mptr[14])*Invmm02;
						H.y = (Aobb[7].x - Mptr[12])*Invmm10 + (Aobb[7].y - Mptr[13])*Invmm11 + (Aobb[7].z - Mptr[14])*Invmm12;
						H.z = (Aobb[7].x - Mptr[12])*Invmm20 + (Aobb[7].y - Mptr[13])*Invmm21 + (Aobb[7].z - Mptr[14])*Invmm22;

						// compute minimum and maximum of bounding box

						BMin = A;
						BMax = G;

						// compute extents for axis aligned bounding box

						float denum;
						glm::vec3 t;

						t = B - A;
						denum = t.x*t.x + t.y*t.y + t.z*t.z;
						if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);
						BoundingBoxExtents.x = 0.5f / denum;

						t = D - A;
						denum = t.x*t.x + t.y*t.y + t.z*t.z;
						if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);
						BoundingBoxExtents.y = 0.5f / denum;

						t = E - A;
						denum = t.x*t.x + t.y*t.y + t.z*t.z;
						if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);
						BoundingBoxExtents.z = 0.5f / denum;

						// compute half extents for axis aligned bounding box

						BoundingBoxHalfExtents.x = BoundingBoxExtents.x*0.5f;
						BoundingBoxHalfExtents.y = BoundingBoxExtents.y*0.5f;
						BoundingBoxHalfExtents.z = BoundingBoxExtents.z*0.5f;

						// compute bounding sphere

						Radius = sqrtf(BoundingBoxHalfExtents.x*BoundingBoxHalfExtents.x +
									   BoundingBoxHalfExtents.y*BoundingBoxHalfExtents.y +
									   BoundingBoxHalfExtents.z*BoundingBoxHalfExtents.z);
					}

					// ----------------------------------------------

					const glm::vec3 &GetBMin() const { return BMin; }
					const glm::vec3 &GetBMax() const { return BMax; }
					const glm::vec3 GetBoundingBoxExtents() const { return BoundingBoxExtents; }
					const glm::vec3 GetBoundingBoxHalfExtents() const { return BoundingBoxHalfExtents; }
					float GetRadius() const { return Radius; }

					// ----------------------------------------------

					glm::vec3 Map(const glm::vec3 &p)
					{
						return glm::vec3((p.x - Mptr[12])*Invmm00 + (p.y - Mptr[13])*Invmm01 + (p.z - Mptr[14])*Invmm02,
										 (p.x - Mptr[12])*Invmm10 + (p.y - Mptr[13])*Invmm11 + (p.z - Mptr[14])*Invmm12,
										 (p.x - Mptr[12])*Invmm20 + (p.y - Mptr[13])*Invmm21 + (p.z - Mptr[14])*Invmm22);
					}

					glm::vec3 UnMap(const glm::vec3 &p)
					{
						return glm::vec3(p.x*M00 + p.y*M10 + p.z*M20 + Mptr[12],
										 p.x*M01 + p.y*M11 + p.z*M21 + Mptr[13],
										 p.x*M02 + p.y*M12 + p.z*M22 + Mptr[14]);
					}

					// ----------------------------------------------
					// ctro / dtor

					BoxSpace()
					{
						Mptr				   = nullptr;
						Aobb				   = nullptr;
						A					   = glm::vec3(0, 0, 0);
						B					   = glm::vec3(0, 0, 0);
						C					   = glm::vec3(0, 0, 0);
						D					   = glm::vec3(0, 0, 0);
						E					   = glm::vec3(0, 0, 0);
						F					   = glm::vec3(0, 0, 0);
						G					   = glm::vec3(0, 0, 0);
						H					   = glm::vec3(0, 0, 0);;
						BMin				   = glm::vec3(0, 0, 0);
						BMax                   = glm::vec3(0, 0, 0);
						BoundingBoxExtents     = glm::vec3(0, 0, 0);
						BoundingBoxHalfExtents = glm::vec3(0, 0, 0);
						M00					   = 0.0f;
						M01					  = 0.0f;
						M02					   = 0.0f;
						M10					   = 0.0f;
						M11					   = 0.0f;
						M12					   = 0.0f;
						M20					   = 0.0f;
						M21					   = 0.0f;
						M22					   = 0.0f;
						Invmm00				   = 0.0f;
						Invmm01				   = 0.0f;
						Invmm02				   = 0.0f;
						Invmm10				   = 0.0f;
						Invmm11				   = 0.0f,
						Invmm12				   = 0.0f;
						Invmm20				   = 0.0f,
						Invmm21				   = 0.0f,
						Invmm22				   = 0.0f;
						Radius				   = 0.0f;
					}

					~BoxSpace()
					{
					}

			};

		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace
*/