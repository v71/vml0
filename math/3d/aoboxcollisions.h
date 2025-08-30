#pragma once

// TODO:
// Axis oriented bounding box vs axis aligned bounding box
// Axis oriented bounding box vs triangle
// Axis oriented bounding box vs capsule
// Axis oriented bounding box vs cylinder

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{

			////////////////////////////////////////////////////////////////////////////////////////////
			// axis projection test ( for internal use )

			static int AOBoxVsAOBoxAxisTest(const glm::vec3 obb1[8],
										    const glm::vec3 obb2[8],
										    const glm::vec3& projectionAxis,
										    float& inOutPenetration,
										    glm::vec3& inOutAxis)
			{
				float min1, max1;
				float min2, max2;
				float distOnAxis1;
				float distOnAxis2;

				min1 =  FLT_MAX;
				max1 = -FLT_MAX;

				min2 =  FLT_MAX;
				max2 = -FLT_MAX;

				// unrolled loop for computing max and min intervals 
				// for projected bounding boxes

				// first vertex

				distOnAxis1 = glm::dot(obb1[0], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[0], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// second vertex

				distOnAxis1 = glm::dot(obb1[1], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[1], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// third vertex

				distOnAxis1 = glm::dot(obb1[2], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[2], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// forth vertex

				distOnAxis1 = glm::dot(obb1[3], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[3], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// fifth vertex

				distOnAxis1 = glm::dot(obb1[4], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[4], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// sixtht vertex

				distOnAxis1 = glm::dot(obb1[5], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[5], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// sevetnh vertex

				distOnAxis1 = glm::dot(obb1[6], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[6], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				//eigtth vertex

				distOnAxis1 = glm::dot(obb1[7], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max1 = glm::max(max1, distOnAxis1);
				min1 = glm::min(min1, distOnAxis1);

				distOnAxis2 = glm::dot(obb2[7], projectionAxis);

				// If further along the axis in + or - dir, set as our max or min

				max2 = glm::max(max2, distOnAxis2);
				min2 = glm::min(min2, distOnAxis2);

				// compute overlap

				float span = glm::max(max1, max2) - glm::min(min1, min2);

				float range = (max1 - min1) + (max2 - min2);

				float penetration = range - span;

				if (penetration > 0.0f)
				{
					
					if (penetration < inOutPenetration)
					{
						// Always want a normal pointed towards the second box.

						glm::vec3 direction = max1 < max2 ? projectionAxis : -projectionAxis;

						inOutPenetration = penetration;
						inOutAxis = direction;
					}

					return 1;
				}

				return 0;
			}

			////////////////////////////////////////////////////////////////////////////////////////////
			// detect collision between two oriented boxes

			static int AOBoxVsAOBoxSAT(const glm::vec3 &pos0, const glm::vec3 &right0, const glm::vec3 &up0, const glm::vec3 &fwd0, const glm::vec3& bounds0,
								       const glm::vec3 &pos1, const glm::vec3 &right1, const glm::vec3 &up1, const glm::vec3 &fwd1, const glm::vec3& bounds1,
								       vml::geo3d::collisions::MTV &mtv)
			{
			
				// fill mtv data structure

				mtv.Distance         = 0.0f;
				mtv.Normal           = glm::vec3(0, 0, 0);
				mtv.ContactPoint     = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal	 = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// transformed half dimension cooordinates for boxes

				glm::vec3 ObbCoordinates0[8];

				// get first orietned bounding box metrics
				// forward vector is negated becasue we want 
				// the vecotr pointing outward the box

				glm::vec3 w0 = right0 * bounds0.x;
				glm::vec3 h0 = up0 * bounds0.y;
				glm::vec3 d0 = fwd0 * bounds0.z;

				ObbCoordinates0[0] = pos0 + w0 + h0 - d0;
				ObbCoordinates0[1] = pos0 - w0 + h0 - d0;
				ObbCoordinates0[2] = pos0 + w0 - h0 - d0;
				ObbCoordinates0[3] = pos0 - w0 - h0 - d0;
				ObbCoordinates0[4] = pos0 + w0 + h0 + d0;
				ObbCoordinates0[5] = pos0 - w0 + h0 + d0;
				ObbCoordinates0[6] = pos0 + w0 - h0 + d0;
				ObbCoordinates0[7] = pos0 - w0 - h0 + d0;

				// get second orietned bounding box metrics

				glm::vec3 ObbCoordinates1[8];

				glm::vec3 w1 = right1 * bounds1.x;
				glm::vec3 h1 = up1 * bounds1.y;
				glm::vec3 d1 = fwd1 * bounds1.z;

				ObbCoordinates1[0] = pos1 + w1 + h1 - d1;
				ObbCoordinates1[1] = pos1 - w1 + h1 - d1;
				ObbCoordinates1[2] = pos1 + w1 - h1 - d1;
				ObbCoordinates1[3] = pos1 - w1 - h1 - d1;
				ObbCoordinates1[4] = pos1 + w1 + h1 + d1;
				ObbCoordinates1[5] = pos1 - w1 + h1 + d1;
				ObbCoordinates1[6] = pos1 + w1 - h1 + d1;
				ObbCoordinates1[7] = pos1 - w1 - h1 + d1;

				glm::vec3 chosenAxis = glm::vec3(0, 0, 0);

				float penetration = FLT_MAX;

				// Collision detection in axes of OBB1  x 3 times

				if (!AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, right0, penetration, chosenAxis)) return 0;
				if (!AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, up0,    penetration, chosenAxis)) return 0;
				if (!AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, fwd0,   penetration, chosenAxis)) return 0;

				// Collision detection in axes of OBB2  x 3 times

				if (!AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, right1, penetration, chosenAxis)) return 0;
				if (!AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, up1,    penetration, chosenAxis)) return 0;
				if (!AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, fwd1,   penetration, chosenAxis)) return 0;

				// Collision detection in axes of cross products of edges of OBB1 and OBB2  x 9 times
				// if axes are close to parallel, skip the test.

				float eps = 0.99f;

				if (glm::abs(glm::dot(right0, right1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(right0, right1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(right0,    up1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(right0,    up1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(right0,   fwd1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(right0,   fwd1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(up0,    right1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(up0,    right1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(up0,       up1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(up0,       up1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(up0,      fwd1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(up0,      fwd1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(fwd0,   right1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(fwd0,   right1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(fwd0,      up1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(fwd0,      up1)), penetration, chosenAxis)) return 0;
				if (glm::abs(glm::dot(fwd0,     fwd1) < eps) && !AOBoxVsAOBoxAxisTest(ObbCoordinates0, ObbCoordinates1, glm::normalize(glm::cross(fwd0,     fwd1)), penetration, chosenAxis)) return 0;

				// compute the mtv

				mtv.Normal   =  chosenAxis;
				mtv.Distance = -penetration * 1.01f;
				
				return 1;
			}

			////////////////////////////////////////////////////////////////////////////////////////////
			// collision between sphere and aobb

			static int AOBoxVsSphere(const glm::vec3 &pos,
									 const glm::vec3 &p0,
									 const glm::vec3 &p1,
									 const glm::vec3 &p2,
									 const glm::vec3 &p3,
									 const glm::vec3 &p4,
									 const glm::vec3 &p5,
									 const glm::vec3 &p6,
									 const glm::vec3 &p7,
									 const glm::vec3 &s,
									 const float radius,
									 vml::geo3d::collisions::MTV &mtv,
									 const float eps = vml::math::EPSILON)
			{
				// clean mtv

				mtv.Distance = 0.0f;
				mtv.Normal = glm::vec3(0, 0, 0);
				mtv.ContactPoint = glm::vec3(0, 0, 0);
				mtv.SurfaceNormal = glm::vec3(0, 0, 0);
				mtv.HasContactPoints = false;

				// compute axis vector

				glm::vec3 right = p1 - p0;
				glm::vec3 up = p3 - p0;
				glm::vec3 fwd = p4 - p0;

				// compute lenghts
				// lengths must be recomputed each frame
				// since we need correct bounding box 
				// half sizes in every direction

				float halfx = sqrtf(right.x*right.x + right.y*right.y + right.z*right.z)*0.5f;
				float halfy = sqrtf(up.x*up.x + up.y*up.y + up.z*up.z)*0.5f;
				float halfz = sqrtf(fwd.x*fwd.x + fwd.y*fwd.y + fwd.z*fwd.z)*0.5f;

				// normalize vectors

				if (halfx > -eps && halfx < eps) halfx = eps;
				if (halfy > -eps && halfy < eps) halfy = eps;
				if (halfz > -eps && halfz < eps) halfz = eps;

				float invhalfx = 0.5f / halfx;
				float invhalfy = 0.5f / halfy;
				float invhalfz = 0.5f / halfz;

				right.x *= invhalfx;
				right.y *= invhalfx;
				right.z *= invhalfx;

				up.x *= invhalfy;
				up.y *= invhalfy;
				up.z *= invhalfy;

				fwd.x *= invhalfz;
				fwd.y *= invhalfz;
				fwd.z *= invhalfz;

				float distance;

				glm::vec3 p = pos;
				glm::vec3 dir = s - pos;

				// right vector

				distance = glm::dot(dir, right);

				if (distance > halfx)
					distance = halfx;

				if (distance < -halfx)
					distance = -halfx;

				p += right * distance;

				// up vecotr

				distance = glm::dot(dir, up);

				if (distance > halfy)
					distance = halfy;

				if (distance < -halfy)
					distance = -halfy;

				p += up * distance;

				// forwar vector

				distance = glm::dot(dir, fwd);

				if (distance > halfz)
					distance = halfz;

				if (distance < -halfz)
					distance = -halfz;

				p += fwd * distance;

				// Sphere and OBB intersect if the (squared) distance from sphere
				// center to point p is less than the (squared) sphere radius

				glm::vec3 v = p - s;

				float l0 = v.x*v.x + v.y*v.y + v.z*v.z;

				if (l0 > -eps && l0 < eps) 
					return 0;

				// half radius

				float l = l0 - radius * radius * 0.25f;

				if (l < 0)
				{

					mtv.Distance = (sqrtf(l0) - radius * 0.5f) * 1.01f;

					l0 = 1.0f / l0;

					mtv.Normal.x = v.x * l0;
					mtv.Normal.y = v.y * l0;
					mtv.Normal.z = v.z * l0;
					
					mtv.SurfaceNormal = mtv.Normal;
					mtv.ContactPoint = p;
					mtv.HasContactPoints = true;

					return 1;
				}

				return 0;
			}

		}	//end of namespace collisions

	}	// end of geo3d namespace

}	// end of vml namespace


