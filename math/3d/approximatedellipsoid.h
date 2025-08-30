#pragma once

////////////////////////////////////////////////////////////////

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{

			class ApproximatedEllipsoid
			{
				private:

					glm::vec3 P[64];
					glm::vec3 R[64];
					glm::vec3 U[64];
					glm::ivec3 I[128];
					int Vertices;
					int Indices;

				public:

					// ------------------------------------------------------------------
					// create approximated ellipsoid

					void Create()
					{
						Vertices = 0;

						P[Vertices++] = (glm::vec3(0.425325, 0.262866, 0));
						P[Vertices++] = (glm::vec3(-0.425325, 0.262866, 0));
						P[Vertices++] = (glm::vec3(-0.425325, -0.262866, 0));
						P[Vertices++] = (glm::vec3(0.425325, -0.262866, 0));
						P[Vertices++] = (glm::vec3(0.262866, 0, 0.425325));
						P[Vertices++] = (glm::vec3(0.262866, 0, -0.425325));
						P[Vertices++] = (glm::vec3(-0.262866, 0, -0.425325));
						P[Vertices++] = (glm::vec3(-0.262866, 0, 0.425325));
						P[Vertices++] = (glm::vec3(0, 0.425325, 0.262866));
						P[Vertices++] = (glm::vec3(0, -0.425325, 0.262866));
						P[Vertices++] = (glm::vec3(0, -0.425325, -0.262866));
						P[Vertices++] = (glm::vec3(0, 0.425325, -0.262866));
						P[Vertices++] = (glm::vec3(0.154508, 0.25, 0.404508));
						P[Vertices++] = (glm::vec3(-0.154508, 0.25, 0.404508));
						P[Vertices++] = (glm::vec3(0, 0, 0.5));
						P[Vertices++] = (glm::vec3(-0.154508, -0.25, 0.404508));
						P[Vertices++] = (glm::vec3(0.154508, -0.25, 0.404508));
						P[Vertices++] = (glm::vec3(0, 0, -0.5));
						P[Vertices++] = (glm::vec3(-0.154508, 0.25, -0.404508));
						P[Vertices++] = (glm::vec3(0.154508, 0.25, -0.404508));
						P[Vertices++] = (glm::vec3(0.154508, -0.25, -0.404508));
						P[Vertices++] = (glm::vec3(-0.154508, -0.25, -0.404508));
						P[Vertices++] = (glm::vec3(0.404508, 0.154508, 0.25));
						P[Vertices++] = (glm::vec3(0.404508, -0.154508, 0.25));
						P[Vertices++] = (glm::vec3(0.5, 0, 0));
						P[Vertices++] = (glm::vec3(0.404508, -0.154508, -0.25));
						P[Vertices++] = (glm::vec3(0.404508, 0.154508, -0.25));
						P[Vertices++] = (glm::vec3(-0.404508, -0.154508, 0.25));
						P[Vertices++] = (glm::vec3(-0.404508, 0.154508, 0.25));
						P[Vertices++] = (glm::vec3(-0.5, 0, 0));
						P[Vertices++] = (glm::vec3(-0.404508, 0.154508, -0.25));
						P[Vertices++] = (glm::vec3(-0.404508, -0.154508, -0.25));
						P[Vertices++] = (glm::vec3(0.25, 0.404508, 0.154508));
						P[Vertices++] = (glm::vec3(0.25, 0.404508, -0.154508));
						P[Vertices++] = (glm::vec3(0, 0.5, 0));
						P[Vertices++] = (glm::vec3(-0.25, 0.404508, -0.154508));
						P[Vertices++] = (glm::vec3(-0.25, 0.404508, 0.154508));
						P[Vertices++] = (glm::vec3(0, -0.5, 0));
						P[Vertices++] = (glm::vec3(0.25, -0.404508, -0.154508));
						P[Vertices++] = (glm::vec3(0.25, -0.404508, 0.154508));
						P[Vertices++] = (glm::vec3(-0.25, -0.404508, 0.154508));
						P[Vertices++] = (glm::vec3(-0.25, -0.404508, -0.154508));

						// 42 vertices
						//	vml::os::Trace("%d\n", Vertices);

						Indices = 0;

						I[Indices++] = (glm::ivec3(4, 12, 14));
						I[Indices++] = (glm::ivec3(14, 12, 13));
						I[Indices++] = (glm::ivec3(14, 13, 7));
						I[Indices++] = (glm::ivec3(12, 8, 13));
						I[Indices++] = (glm::ivec3(4, 14, 16));
						I[Indices++] = (glm::ivec3(16, 14, 15));
						I[Indices++] = (glm::ivec3(16, 15, 9));
						I[Indices++] = (glm::ivec3(14, 7, 15));
						I[Indices++] = (glm::ivec3(5, 17, 19));
						I[Indices++] = (glm::ivec3(19, 17, 18));
						I[Indices++] = (glm::ivec3(19, 18, 11));
						I[Indices++] = (glm::ivec3(17, 6, 18));
						I[Indices++] = (glm::ivec3(5, 20, 17));
						I[Indices++] = (glm::ivec3(17, 20, 21));
						I[Indices++] = (glm::ivec3(17, 21, 6));
						I[Indices++] = (glm::ivec3(20, 10, 21));
						I[Indices++] = (glm::ivec3(0, 22, 24));
						I[Indices++] = (glm::ivec3(24, 22, 23));
						I[Indices++] = (glm::ivec3(24, 23, 3));
						I[Indices++] = (glm::ivec3(22, 4, 23));
						I[Indices++] = (glm::ivec3(0, 24, 26));
						I[Indices++] = (glm::ivec3(26, 24, 25));
						I[Indices++] = (glm::ivec3(26, 25, 5));
						I[Indices++] = (glm::ivec3(24, 3, 25));
						I[Indices++] = (glm::ivec3(2, 27, 29));
						I[Indices++] = (glm::ivec3(29, 27, 28));
						I[Indices++] = (glm::ivec3(29, 28, 1));
						I[Indices++] = (glm::ivec3(27, 7, 28));
						I[Indices++] = (glm::ivec3(2, 29, 31));
						I[Indices++] = (glm::ivec3(31, 29, 30));
						I[Indices++] = (glm::ivec3(31, 30, 6));
						I[Indices++] = (glm::ivec3(29, 1, 30));
						I[Indices++] = (glm::ivec3(8, 32, 34));
						I[Indices++] = (glm::ivec3(34, 32, 33));
						I[Indices++] = (glm::ivec3(34, 33, 11));
						I[Indices++] = (glm::ivec3(32, 0, 33));
						I[Indices++] = (glm::ivec3(8, 34, 36));
						I[Indices++] = (glm::ivec3(36, 34, 35));
						I[Indices++] = (glm::ivec3(36, 35, 1));
						I[Indices++] = (glm::ivec3(34, 11, 35));
						I[Indices++] = (glm::ivec3(9, 37, 39));
						I[Indices++] = (glm::ivec3(39, 37, 38));
						I[Indices++] = (glm::ivec3(39, 38, 3));
						I[Indices++] = (glm::ivec3(37, 10, 38));
						I[Indices++] = (glm::ivec3(9, 40, 37));
						I[Indices++] = (glm::ivec3(37, 40, 41));
						I[Indices++] = (glm::ivec3(37, 41, 10));
						I[Indices++] = (glm::ivec3(40, 2, 41));
						I[Indices++] = (glm::ivec3(8, 12, 32));
						I[Indices++] = (glm::ivec3(32, 12, 22));
						I[Indices++] = (glm::ivec3(32, 22, 0));
						I[Indices++] = (glm::ivec3(12, 4, 22));
						I[Indices++] = (glm::ivec3(11, 33, 19));
						I[Indices++] = (glm::ivec3(19, 33, 26));
						I[Indices++] = (glm::ivec3(19, 26, 5));
						I[Indices++] = (glm::ivec3(33, 0, 26));
						I[Indices++] = (glm::ivec3(4, 16, 23));
						I[Indices++] = (glm::ivec3(23, 16, 39));
						I[Indices++] = (glm::ivec3(23, 39, 3));
						I[Indices++] = (glm::ivec3(16, 9, 39));
						I[Indices++] = (glm::ivec3(5, 25, 20));
						I[Indices++] = (glm::ivec3(20, 25, 38));
						I[Indices++] = (glm::ivec3(20, 38, 10));
						I[Indices++] = (glm::ivec3(25, 3, 38));
						I[Indices++] = (glm::ivec3(7, 13, 28));
						I[Indices++] = (glm::ivec3(28, 13, 36));
						I[Indices++] = (glm::ivec3(28, 36, 1));
						I[Indices++] = (glm::ivec3(13, 8, 36));
						I[Indices++] = (glm::ivec3(6, 30, 18));
						I[Indices++] = (glm::ivec3(18, 30, 35));
						I[Indices++] = (glm::ivec3(18, 35, 11));
						I[Indices++] = (glm::ivec3(30, 1, 35));
						I[Indices++] = (glm::ivec3(7, 27, 15));
						I[Indices++] = (glm::ivec3(15, 27, 40));
						I[Indices++] = (glm::ivec3(15, 40, 9));
						I[Indices++] = (glm::ivec3(27, 2, 40));
						I[Indices++] = (glm::ivec3(6, 21, 31));
						I[Indices++] = (glm::ivec3(31, 21, 41));
						I[Indices++] = (glm::ivec3(31, 41, 2));
						I[Indices++] = (glm::ivec3(21, 10, 41));

						//	vml::os::Trace("%d\n", Indices);

					}

					// -----------------------------------------------------------------------------

					bool Transform( const glm::vec3 &pos,
									const glm::vec3 &right,
									const glm::vec3 &up,
									const glm::vec3 &fwd,
									const glm::vec3 &ellipsoidradius,
									const glm::vec3 &pos1,
									const glm::vec3 &right1,
									const glm::vec3 &up1,
									const glm::vec3 &fwd1,
									const glm::vec3 &ellipsoidradius1,
									vml::geo3d::collisions::MTV &mtv,
									const float eps = vml::math::EPSILON )
					{
					
						// compose rotation matrix

						float xradius = ellipsoidradius.x;
						float yradius = ellipsoidradius.y;
						float zradius = ellipsoidradius.z;

						// scale parent matrix

						float M00 = right.x * xradius;
						float M01 = right.y * xradius;
						float M02 = right.z * xradius;

						float M10 = up.x * yradius;
						float M11 = up.y * yradius;
						float M12 = up.z * yradius;

						float M20 = fwd.x * zradius;
						float M21 = fwd.y * zradius;
						float M22 = fwd.z * zradius;

						// unroll loop

						for (size_t i = 0; i < Vertices; ++i)
						{
							R[i].x = P[i].x * M00 + P[i].y * M10 + P[i].z * M20 + pos.x;
							R[i].y = P[i].x * M01 + P[i].y * M11 + P[i].z * M21 + pos.y;
							R[i].z = P[i].x * M02 + P[i].y * M12 + P[i].z * M22 + pos.z;
						}
												
						// extract rotation matrix
						// we need only the rotational part
						// thus the matrix is multiplied by the inverse
						// scaling factors, also the matrix is 
						// scaled by the ellipsoid half sizes

						xradius = 0.5f * ellipsoidradius1.x;
						yradius = 0.5f * ellipsoidradius1.y;
						zradius = 0.5f * ellipsoidradius1.z;

						// scale parent matrix

						M00 = right1.x  * xradius;
						M01 = right1.y  * xradius;
						M02 = right1.z  * xradius;

						M10 = up1.x     * yradius;
						M11 = up1.y     * yradius;
						M12 = up1.z     * yradius;

						M20 = fwd1.x    * zradius;
						M21 = fwd1.y    * zradius;
						M22 = fwd1.z    * zradius;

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

						for (size_t i = 0; i < Vertices; ++i)
						{
							U[i].x = (R[i].x - pos1.x)*Invmm00 + (R[i].y - pos1.y)*Invmm01 + (R[i].z - pos1.z)*Invmm02;
							U[i].y = (R[i].x - pos1.x)*Invmm10 + (R[i].y - pos1.y)*Invmm11 + (R[i].z - pos1.z)*Invmm12;
							U[i].z = (R[i].x - pos1.x)*Invmm20 + (R[i].y - pos1.y)*Invmm21 + (R[i].z - pos1.z)*Invmm22;
						}

						// clear mtv

						mtv.Distance = 0;
						mtv.Normal = glm::vec3(0,0,0);
						mtv.ContactPoint = glm::vec3(0, 0, 0);
						mtv.SurfaceNormal = glm::vec3(0, 0, 0);
						mtv.HasContactPoints = false;

						bool collision = false;

						for (size_t id = 0; id < Indices; ++id)
						{

							size_t i0 = I[id].x;
							size_t i1 = I[id].y;
							size_t i2 = I[id].z;

							//	vml::DebugRender.DrawTriangle(p1, p2, p3, vml::colors::Red, view);
							//	vml::DebugRender.DrawArrow(p1, p1 + normal * 10.0f, vml::colors::White, view);

							glm::vec3 contactpoint = vml::geo3d::distances::ClosestSpherePointToTriangle(glm::vec3(0, 0, 0), U[i0], U[i1], U[i2]);

							float dist = contactpoint.x*contactpoint.x + contactpoint.y*contactpoint.y + contactpoint.z*contactpoint.z;

							if (dist < -eps || dist > eps)
							{
								if (dist < 1 + eps)
								{

									dist = 1.0f / sqrtf(dist);

									glm::vec3 dir((contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist),
												  (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist),
												  (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist));

									float magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

									if (magnitude < -vml::math::EPSILON || magnitude > vml::math::EPSILON)
									{
											
											magnitude = sqrtf(magnitude);

											float maxDistance = magnitude * 1.01f;

											if (maxDistance > mtv.Distance)
											{
												
												magnitude = 1.0f / magnitude;
											
												// copy mtv into resulting mtv
												// it conatins farthest penetrartion distance and direction
												// surface normal is computed here along with triangle vertices

												mtv.Distance = maxDistance;

												// unmapped contact point

												mtv.ContactPoint.x   = contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + pos1.x;		
												mtv.ContactPoint.y   = contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + pos1.y;
												mtv.ContactPoint.z   = contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + pos1.z;

												mtv.SurfaceNormal    = glm::normalize(glm::cross(R[i1] - R[i0], R[i2] - R[i0]));

												// pointing out of sphere center

												mtv.Normal.x	     = dir.x*magnitude;		
												mtv.Normal.y		 = dir.y*magnitude;
												mtv.Normal.z		 = dir.z*magnitude;

												// contact surface

												mtv.P0			     = R[i0];
												mtv.P1			     = R[i1];
												mtv.P2			     = R[i2];

												mtv.HasContactPoints = true;

											}

											collision = true;

											//	vml::DebugRender.DrawTriangle(p0, p1, p2, vml::colors::Green, view);

									}
								}
							}
						}

						return collision;
					}

					glm::vec3 GetPoint(int i)
					{
						return glm::vec3(R[i]);
					}

					glm::ivec3 GetSurfaceIndices( int i )
					{
						return glm::ivec3(I[i]);
					}

					unsigned int GetVerticesCount()
					{
						return Vertices;
					}

					unsigned int GetSurfaceIndicesCount()
					{
						return Indices;
					}
					// -----------------------------------------------------------------------------
					// ctor / dtor

					ApproximatedEllipsoid()
					{
						Create();
					}

					~ApproximatedEllipsoid()
					{}
			};

		}
	}
}
