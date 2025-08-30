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

//////////////////////////////////////////////////////////////////////////////
// TO DO :

namespace vml
{
	namespace meshes
	{
		//////////////////////////////////////////////////////////////////
		//	surface class

		typedef struct AlignedSurfaceDataStruct
		{
			int			 Id;					// surface id
			int			 I1, I2, I3;			// vertex indices
			glm::vec3	 Normal;				// normal
			glm::vec3	 EdgeNormal1;			// edge normal 
			glm::vec3	 EdgeNormal2;			// edge normal
			glm::vec3	 EdgeNormal3;			// edge normal
			float		 D0;					// dotproduct ( p0,normal )
			float		 D1;					// dotproduct ( p1,normal )
			float		 D2;					// dotproduct ( p2,normal )
			float		 D3;					// dotproduct ( p3,normal )
			float		 Area;					// surface area
			unsigned int Flags;					// flags 
		} Surface3d;

		/////////////////////////////////////////////////////////////////
		// mesh class
			
		class MeshBuilder 
		{
			
			private:
	
				// ---------------------------------------------------------------

				unsigned int					Surfaces;				// Triangles for this mesh
				unsigned int					Vertices;				// Vertices for this mesh
				unsigned int					Indices;				// vbo indices for surfaces
				unsigned int					Flags;					// operation on mesh data flag
				float							Radius;					// radius
				glm::vec3						BoundingBoxMin;			// bounding box minimum
				glm::vec3						BoundingBoxMax;			// bounding box maximum
				glm::vec3						BoundingBoxExtents;		// bounding box dimensions
				std::vector<Vertex3d>			VertexArray;			// array of vertices
				std::vector<Surface3d>			SurfaceArray;			// array of surfaces
				std::vector<unsigned int>		SurfaceIndices;			// vbo surface indices 	
				GLuint							VertexBufferObject;		// vertex buffer object
				GLuint							IndexBufferObject;		// surface index buffer object
				std::string						ResourceFileName;		// resource file name
				std::string						ResourceFileNameExt;	// resource file name extension
				int							   *TriangleAdjacency;

				// ---------------------------------------------------------------
				// Memory clearing :
				// Resets all data to initial values (0) and 
				// clears vertex, surface and surface indices arrays
				// releases also vao(s).

				void ReleaseAll()
				{
					// sets data members to initial values

					Surfaces		    = 0;
					Vertices		    = 0;
					Indices			    = 0;
					Flags			    = 0;
					Radius			    = 0;
					BoundingBoxMin      = glm::vec3(0, 0, 0);
					BoundingBoxMax      = glm::vec3(0, 0, 0);
					BoundingBoxExtents  = glm::vec3(0, 0, 0);
					ResourceFileName    = "";
					ResourceFileNameExt = "";

					if (TriangleAdjacency) {
						delete TriangleAdjacency; TriangleAdjacency = nullptr;
					}

					// cancel main data buffers

					VertexArray.clear();
					SurfaceArray.clear();
					SurfaceIndices.clear();

					vml::bits32::SetToFalse(Flags, INITTED);

				}

				// ---------------------------------------------------------------
				// metrics computations for surface

				void ComputeSurfaceMetrics(Surface3d &surface, const glm::vec3 &v0, const glm::vec3 &v1, const glm::vec3 &v2)
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot compute metrics, mesh %s is not initted", ResourceFileName.c_str());

					glm::vec3 u, v, p;

					// normal

					u = v1 - v0;
					v = v2 - v0;
					surface.Normal = glm::normalize(glm::cross(u, v));
					surface.D0 = -glm::dot(surface.Normal, v0);

					// compute first edge normal

					p = v0 + surface.Normal;
					u = p - v0;
					v = v2 - v0;
					surface.EdgeNormal1 = glm::normalize(glm::cross(u, v));
					surface.D1 = -glm::dot(surface.EdgeNormal1, v0);

					// compute second edge normal

					p = v1 + surface.Normal;
					u = p - v1;
					v = v0 - v1;
					surface.EdgeNormal2 = glm::normalize(glm::cross(u, v));
					surface.D2 = -glm::dot(surface.EdgeNormal2, v1);

					// compute third edge normal

					p = v1 + surface.Normal;
					u = p - v2;
					v = v1 - v2;
					surface.EdgeNormal3 = glm::normalize(glm::cross(u, v));
					surface.D3 = -glm::dot(surface.EdgeNormal3, v2);

					// compute surface area 

					u = v1 - v0;
					v = v2 - v0;
					p = glm::cross(u, v);
					surface.Area = fabs(0.5f *( sqrtf( p.x*p.x + p.y*p.y+ p.z*p.z) ) );

				}

		public:

				// ---------------------------------------------------------------
				// mesh modifiers flags ( internal, written in flags member data )

				static const unsigned int INITTED				= vml::bits32::BIT0;
				static const unsigned int FINALIZED				= vml::bits32::BIT1;

				// ---------------------------------------------------------------
				// mesh modifiers flags ( written in flags member data )

				static const unsigned int PER_FACE_NORMALS		= vml::bits32::BIT7;
				static const unsigned int SHARED_NORMALS		= vml::bits32::BIT8;

				static const unsigned int FIT_TO_UNIT_BOX		= vml::bits32::BIT16;
				static const unsigned int VERTICES_TRANSFORMED	= vml::bits32::BIT17;
				static const unsigned int METRICS_COMPUTED		= vml::bits32::BIT18;

				// ---------------------------------------------------------------
				// Returns a list containing the indices of unused vertices

				std::vector<size_t> CountUnusedVertices()
				{
					std::vector<size_t> list;

					size_t Vertices = VertexArray.size();
					size_t  Surfaces = SurfaceArray.size();
					
					// allocates memory

					byte *VertexCache = new byte[Vertices];

					memset(VertexCache, 0, Vertices * sizeof(byte));
					
					// for each vertex , flag it if
					// it belongs to a surface

					for (size_t i=0; i<Surfaces; ++i)
					{
						VertexCache[ SurfaceArray[i].I1 ] = 1;
						VertexCache[ SurfaceArray[i].I2 ] = 1;
						VertexCache[ SurfaceArray[i].I3 ] = 1;
					}

					for (size_t i = 0; i < Vertices; i++)
					{
						if (VertexCache[i] == 0)
							list.emplace_back(i);
					}

					delete[](VertexCache);
					VertexCache = nullptr;

					return list;
				}

				// ---------------------------------------------------------------
				// create a surface 

				Surface3d CreateSurface( int id,
									     const glm::vec3 &v0, const glm::vec3 &v1, const glm::vec3 &v2,
									     int i1, int i2, int i3,
									     unsigned int flags)
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot compute metrics, mesh %s is not initted", ResourceFileName.c_str());

					Surface3d surface;

					surface.Id = id;
					surface.I1 = i1;
					surface.I2 = i2;
					surface.I3 = i3;
					surface.Flags = flags;

					ComputeSurfaceMetrics(surface, v0, v1, v2);

					return surface;
				}

				// ---------------------------------------------------------------
				// invert surfaces

				void InvertSurfaces()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot invert surfaces, mesh %s is not initted", ResourceFileName.c_str());

					for (size_t i = 0; i < Surfaces; i++)
					{

						int temp = SurfaceArray[i].I1;
						SurfaceArray[i].I1 = SurfaceArray[i].I3;
						SurfaceArray[i].I3 = temp;

						int i1 = SurfaceArray[i].I1;
						int i2 = SurfaceArray[i].I2;
						int i3 = SurfaceArray[i].I3;

						glm::vec3 v1(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						glm::vec3 v2(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i2].Pos[2]);
						glm::vec3 v3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i3].Pos[2]);

						// compute surface metrics

						ComputeSurfaceMetrics(SurfaceArray[i], v1, v2, v3);

					}
				}

				// ---------------------------------------------------------------
				// Compute mesh metrics, bounding box, boung spheres and
				// center model at local origin

				void ComputeMetrics()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot compute metrics, mesh %s is not initted", ResourceFileName.c_str());

					BoundingBoxMin = glm::vec3( FLT_MAX,  FLT_MAX,  FLT_MAX);
					BoundingBoxMax = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

					for (size_t i = 0; i < Vertices; i++)
					{
						if (VertexArray[i].Pos[0] <= BoundingBoxMin.x) BoundingBoxMin.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] <= BoundingBoxMin.y) BoundingBoxMin.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] <= BoundingBoxMin.z) BoundingBoxMin.z = VertexArray[i].Pos[2];
						if (VertexArray[i].Pos[0] >= BoundingBoxMax.x) BoundingBoxMax.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] >= BoundingBoxMax.y) BoundingBoxMax.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] >= BoundingBoxMax.z) BoundingBoxMax.z = VertexArray[i].Pos[2];
					}

					glm::vec3 Center = (BoundingBoxMax + BoundingBoxMin)*0.5f;

					// subtract center from every vertex this centres 
					// the mesh at (0,0,0) in mesh's coordinates

					for (size_t i = 0; i < Vertices; ++i)
					{
						VertexArray[i].Pos[0] -= Center.x;
						VertexArray[i].Pos[1] -= Center.y;
						VertexArray[i].Pos[2] -= Center.z;
						VertexArray[i].Pos[3] = 1;
					}

					BoundingBoxMax -= Center;
					BoundingBoxMin -= Center;
					BoundingBoxExtents = BoundingBoxMax - BoundingBoxMin;

					// compute mesh bounding sphere

					Radius = -FLT_MAX;

					for (size_t i = 0; i < Vertices; i++)
					{
						float d = VertexArray[i].Pos[0] * VertexArray[i].Pos[0] +
								  VertexArray[i].Pos[1] * VertexArray[i].Pos[1] +
								  VertexArray[i].Pos[2] * VertexArray[i].Pos[2];

						if (d >= Radius) Radius = d;
					}

					Radius = sqrtf(Radius);

					// recompute surface metrics

					for (size_t i = 0; i < Surfaces; i++)
					{
						int i1 = SurfaceArray[i].I1;
						int i2 = SurfaceArray[i].I2;
						int i3 = SurfaceArray[i].I3;
						glm::vec3 v1(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						glm::vec3 v2(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i2].Pos[2]);
						glm::vec3 v3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i3].Pos[2]);
					
						// compute surface metrics

						ComputeSurfaceMetrics(SurfaceArray[i], v1, v2, v3);

					}

					// setting flag for metrics having been computed

					vml::bits32::SetToTrue(Flags, METRICS_COMPUTED);

				}

				// ---------------------------------------------------------------
				// create indices

				void CreateSurfaceIndices()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot compute indices, mesh %s is not initted", ResourceFileName.c_str());

					Indices = 0;

					SurfaceIndices.clear();

					for (size_t i = 0; i < Surfaces; ++i)
					{
						SurfaceIndices.emplace_back(SurfaceArray[i].I1);
						SurfaceIndices.emplace_back(SurfaceArray[i].I2);
						SurfaceIndices.emplace_back(SurfaceArray[i].I3);
					}

					Indices = (int)SurfaceIndices.size();
				}

				// ---------------------------------------------------------------
				// rescale model to fit in a unit box along its major axis 

				void FitToUnitBox()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot compute box fitting, mesh %s is not initted", ResourceFileName.c_str());

					BoundingBoxMin = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
					BoundingBoxMax = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

					for (size_t i = 0; i < Vertices; i++)
					{
						if (VertexArray[i].Pos[0] <= BoundingBoxMin.x) BoundingBoxMin.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] <= BoundingBoxMin.y) BoundingBoxMin.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] <= BoundingBoxMin.z) BoundingBoxMin.z = VertexArray[i].Pos[2];
						if (VertexArray[i].Pos[0] >= BoundingBoxMax.x) BoundingBoxMax.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] >= BoundingBoxMax.y) BoundingBoxMax.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] >= BoundingBoxMax.z) BoundingBoxMax.z = VertexArray[i].Pos[2];
					}

					glm::vec3 delta = BoundingBoxMax - BoundingBoxMin;

					double l = 1.0 / vml::math::ranges::Max(delta.x, delta.y, delta.z);

					for (size_t i = 0; i < Vertices; i++)
					{
						VertexArray[i].Pos[0] *= l;
						VertexArray[i].Pos[1] *= l;
						VertexArray[i].Pos[2] *= l;
					}

					// setting flag for unit box fitting

					vml::bits32::SetToTrue(Flags, FIT_TO_UNIT_BOX);

					// compute mesh metrics

					ComputeMetrics();

				}

				// ---------------------------------------------------------------
				// classic normal computation

				void ComputePerFaceNormals(float eps=vml::math::EPSILON)
				{
					vml::os::Warning("per vertex normals");

					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot compute per face normals if mesh %s is not initted", ResourceFileName.c_str());

					// zero out the entire array

					for (size_t i = 0; i < Vertices; ++i)
					{
						VertexArray[i].Normal[0] = 0.0f;
						VertexArray[i].Normal[1] = 0.0f;
						VertexArray[i].Normal[2] = 0.0f;
					}

					// compute mesh normals

					for (size_t i = 0; i < Surfaces; ++i)
					{

						int p1 = SurfaceArray[i].I1;
						int p2 = SurfaceArray[i].I2;
						int p3 = SurfaceArray[i].I3;

						const glm::vec3 &n = SurfaceArray[i].Normal;

						VertexArray[p1].Normal[0] += n.x;
						VertexArray[p1].Normal[1] += n.y;
						VertexArray[p1].Normal[2] += n.z;

						VertexArray[p2].Normal[0] += n.x;
						VertexArray[p2].Normal[1] += n.y;
						VertexArray[p2].Normal[2] += n.z;

						VertexArray[p3].Normal[0] += n.x;
						VertexArray[p3].Normal[1] += n.y;
						VertexArray[p3].Normal[2] += n.z;

					}

					// normalize vertex normals

					for (size_t i = 0; i < Vertices; ++i)
					{

						float d = sqrtf(VertexArray[i].Normal[0] * VertexArray[i].Normal[0] +
										VertexArray[i].Normal[1] * VertexArray[i].Normal[1] +
										VertexArray[i].Normal[2] * VertexArray[i].Normal[2]);

						if (d > -eps && d < eps) d = 1.0f / eps;
						else d = 1.0f / d;

						VertexArray[i].Normal[0] *= d;
						VertexArray[i].Normal[1] *= d;
						VertexArray[i].Normal[2] *= d;
					}

					// setting flag for triangle connectivity

					vml::bits32::SetToTrue(Flags, PER_FACE_NORMALS);
				}

				// ---------------------------------------------------------------
				// shared vertices normal computation

				void ComputeSharedNormals()
				{
					vml::os::Warning("shared normals");

					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot compute shared normals if mesh %s is not initted", ResourceFileName.c_str());

					// vertex data structure for multimap hashing

					struct HashedVertex
					{
						float v[3];

						HashedVertex(float *p)
						{
							v[0] = p[0];
							v[1] = p[1];
							v[2] = p[2];
						}

						__forceinline bool operator< (const HashedVertex& a) const
						{
							return memcmp(v, a.v, 3 * sizeof(float)) < 0;
						}

					};

					// multimap for vertex hashing

					std::multimap< HashedVertex, int > Hash;

					// zero out the entire array

					for (size_t i = 0; i < VertexArray.size(); ++i)
					{
						VertexArray[i].Normal[0] = 0.0f;
						VertexArray[i].Normal[1] = 0.0f;
						VertexArray[i].Normal[2] = 0.0f;
					}

					// normal computation taking
					// account of shared vertices

					for (size_t i = 0; i < SurfaceArray.size(); ++i)
					{
						Hash.insert(std::pair<HashedVertex, int>(HashedVertex(VertexArray[SurfaceArray[i].I1].Pos), i));
						Hash.insert(std::pair<HashedVertex, int>(HashedVertex(VertexArray[SurfaceArray[i].I2].Pos), i));
						Hash.insert(std::pair<HashedVertex, int>(HashedVertex(VertexArray[SurfaceArray[i].I3].Pos), i));
					}

					// find which vertex belongs to which surface and
					// accumulate normals , normalize and store in the 
					// mesh's vertex data struct

					std::multimap<HashedVertex, int>::iterator it;

					for (size_t i = 0; i < VertexArray.size(); ++i)
					{

						std::pair<std::multimap<HashedVertex, int>::iterator, std::multimap<HashedVertex, int>::iterator> ht;

						ht = Hash.equal_range(HashedVertex(VertexArray[i].Pos));
						
						glm::vec3 N(0, 0, 0);

						int count = 0;

						for (it = ht.first; it != ht.second; ++it)
						{

							int SurfaceIndex = (*it).second;

							const glm::vec3 &n = SurfaceArray[SurfaceIndex].Normal;

							N.x += n.x;
							N.y += n.y;
							N.z += n.z;

							count++;

						}

						N /= count;

						glm::vec3 normal = glm::normalize(N);

						VertexArray[i].Normal[0] = normal.x;
						VertexArray[i].Normal[1] = normal.y;
						VertexArray[i].Normal[2] = normal.z;

					}

					// setting flag for triangle connectivity

					vml::bits32::SetToTrue(Flags, SHARED_NORMALS);
				}

				/////////////////////////////////////////////
				// triangle adiacency

				int ComputeTriangleAdjacency()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot compute triangle adjacency, mesh %s is not initted", ResourceFileName.c_str());

					// vertex data structure for multimap hashing

					struct HashedVertex
					{
						float v[3];

						HashedVertex(float *p)
						{
							v[0] = p[0];
							v[1] = p[1];
							v[2] = p[2];
						}

						HashedVertex(float x,float y,float z)
						{
							v[0] = x;
							v[1] = y;
							v[2] = z;
						}

						__forceinline bool operator< (const HashedVertex& a) const
						{
							return memcmp(v, a.v, 3 * sizeof(float)) < 0;
						}

					};

					// end of vertex data structure

					std::multimap<HashedVertex, int> Hash;
					std::pair<std::multimap<HashedVertex, int>::iterator, std::multimap<HashedVertex, int>::iterator> ht[3];
					std::multimap<HashedVertex, int>::iterator it;
					std::pair< std::set<int>::iterator, bool > pr;
					std::set<int> AdjacencySet;
					
					size_t Surfaces = SurfaceArray.size();

					for (size_t i = 0; i < Surfaces; ++i)
					{
						
						size_t i1 = SurfaceArray[i].I1;
						size_t i2 = SurfaceArray[i].I2;
						size_t i3 = SurfaceArray[i].I3;

						HashedVertex v0(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						HashedVertex v1(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i2].Pos[2]);
						HashedVertex v2(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i3].Pos[2]);

						Hash.insert(std::pair<HashedVertex, size_t>(v0, i));
						Hash.insert(std::pair<HashedVertex, size_t>(v1, i));
						Hash.insert(std::pair<HashedVertex, size_t>(v2, i));
						
					}
					
					if (TriangleAdjacency)
					{
						delete TriangleAdjacency;
						TriangleAdjacency = nullptr;
					}

					TriangleAdjacency = new int[Surfaces*3];

					for (size_t i = 0; i < Surfaces; i++)
					{
						size_t i1 = SurfaceArray[i].I1;
						size_t i2 = SurfaceArray[i].I2;
						size_t i3 = SurfaceArray[i].I3;

						TriangleAdjacency[3 * i    ] = -1;
						TriangleAdjacency[3 * i + 1] = -1;
						TriangleAdjacency[3 * i + 2] = -1;

						HashedVertex v0(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						HashedVertex v1(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i2].Pos[2]);
						HashedVertex v2(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i3].Pos[2]);
						
						ht[0] = Hash.equal_range(v0);
						ht[1] = Hash.equal_range(v1);
						ht[2] = Hash.equal_range(v2);
						
						// p12 side

						AdjacencySet.clear();

						for (it = ht[0].first; it != ht[0].second; ++it)
						{
							if ((*it).second == i) continue;

							AdjacencySet.insert((*it).second);
						}

						for (it = ht[1].first; it != ht[1].second; ++it)
						{
							if ((*it).second == i) continue;

							pr = AdjacencySet.insert((*it).second);

							if (pr.second == false)
							{
								TriangleAdjacency[3*i]	= *(pr.first);	break;
							}
						}
						
						// p23 side

						AdjacencySet.clear();

						for (it = ht[1].first; it != ht[1].second; ++it)
						{
							if ((*it).second == i) continue;

							AdjacencySet.insert((*it).second);
						}

						for (it = ht[2].first; it != ht[2].second; ++it)
						{
							if ((*it).second == i) continue;

							pr = AdjacencySet.insert((*it).second);

							if (pr.second == false)
							{
								TriangleAdjacency[3 * i+1] = *(pr.first);	break;
							}
						}

						// p31 side

						AdjacencySet.clear();

						for (it = ht[2].first; it != ht[2].second; ++it)
						{
							if ((*it).second == i) continue;

							AdjacencySet.insert((*it).second);
						}

						for (it = ht[0].first; it != ht[0].second; ++it)
						{
							if ((*it).second == i) continue;

							pr = AdjacencySet.insert((*it).second);

							if (pr.second == false)
							{
								TriangleAdjacency[3 * i + 2] = *(pr.first);	break;
							}
						}
					
					}
					
					return true;
				}

				// ---------------------------------------------------------------
				//	query functions 

				unsigned int GetFlags()						const { return Flags; }
				bool AreNormalsComputed()					const { return vml::bits32::Get(Flags, PER_FACE_NORMALS); }
				bool AreSharedNormalsComputed()				const { return vml::bits32::Get(Flags, SHARED_NORMALS); }
				bool IsBoxNormalized()						const { return vml::bits32::Get(Flags, FIT_TO_UNIT_BOX); }
				bool IsFinalized()							const { return vml::bits32::Get(Flags, FINALIZED); }
				unsigned int GetIndicesCount()				const { return Indices; }
				unsigned int GetSurfaceCount()				const { return Surfaces; }
				unsigned int GetVertexCount()				const { return Vertices; }
				float GetRadius()							const { return Radius; }
				float GetWidth()							const { return BoundingBoxExtents[0]; }
				float GetHeight()							const { return BoundingBoxExtents[1]; }
				float GetDepth()							const { return BoundingBoxExtents[2]; }
				bool IsInitted()							const { return vml::bits32::Get(Flags, INITTED);}
				const glm::vec3 &GetBoundingBoxMin()		const { return BoundingBoxMin; }
				const glm::vec3 &GetBoundingBoxMax()		const { return BoundingBoxMax; }
				const glm::vec3 &GetBoundingBoxExtents()	const { return BoundingBoxExtents; }
				const std::string &GetResourceFileName()	const { return ResourceFileName; }
				bool ValidateMesh()							const { if (Vertices > 0 && Surfaces > 0) return true; return false; }
				glm::vec3 GetVertexPosAt(const size_t i)	const { return glm::vec3(VertexArray[i].Pos[0], VertexArray[i].Pos[1], VertexArray[i].Pos[2]); }
				glm::vec3 GetVertexNormalAt(const size_t i) const { return glm::vec3(VertexArray[i].Normal[0], VertexArray[i].Normal[1], VertexArray[i].Normal[2]); }
				glm::vec2 GetVertexUVAt(const size_t i)		const { return glm::vec2(VertexArray[i].UV[0], VertexArray[i].UV[1]); }
				glm::vec4 GetVertexColorAt(const size_t i)	const { return glm::vec4(VertexArray[i].Color[0], VertexArray[i].Color[1], VertexArray[i].Color[2], VertexArray[i].Color[3]); }
		
				// ---------------------------------------------------------------
				// returns a mesh vertex3d data struct from mesbuilder vertex class

				Vertex3d GetVertexAt(int pos) 
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot compute metrics, mesh %s is not initted", ResourceFileName.c_str());

					Vertex3d vertex;
					
					vertex.Pos[0]	 = VertexArray[pos].Pos[0];
					vertex.Pos[1]	 = VertexArray[pos].Pos[1];
					vertex.Pos[2]	 = VertexArray[pos].Pos[2];
					vertex.Pos[3]	 = 1;

					vertex.Normal[0] = VertexArray[pos].Normal[0];
					vertex.Normal[1] = VertexArray[pos].Normal[1];
					vertex.Normal[2] = VertexArray[pos].Normal[2];

					vertex.UV[0]	 = VertexArray[pos].UV[0];
					vertex.UV[1]	 = VertexArray[pos].UV[1];

					vertex.Color[0]  = VertexArray[pos].Color[0];
					vertex.Color[1]  = VertexArray[pos].Color[1];
					vertex.Color[2]  = VertexArray[pos].Color[2];
					vertex.Color[3]  = VertexArray[pos].Color[3];

					// Pads the struct out to 64 bytes for performance increase

					vertex.Padding[ 0] = 0;
					vertex.Padding[ 1] = 0;
					vertex.Padding[ 2] = 0;
					vertex.Padding[ 3] = 0;
					vertex.Padding[ 4] = 0;
					vertex.Padding[ 5] = 0;
					vertex.Padding[ 6] = 0;
					vertex.Padding[ 7] = 0;
					vertex.Padding[ 8] = 0;
					vertex.Padding[ 9] = 0;
					vertex.Padding[10] = 0;
					vertex.Padding[11] = 0;

					return vertex; 
				}
			
				// ---------------------------------------------------------------
				// returns pointer to surface at position

				const Surface3d &GetSurfaceAt(int pos) const
				{
					return SurfaceArray[pos];
				}

				// ----------------------------------------------------------------
				// get a vector containig the indices af a single surface

				const glm::ivec3 GetIndicesAtSurface(const size_t id) const
				{
					return glm::ivec3(SurfaceArray[id].I1, SurfaceArray[id].I2, SurfaceArray[id].I3);
				}

				// ---------------------------------------------------------------
				// returns pointer to vertex array

				const std::vector<Vertex3d> &GetVertexArray() const
				{
					return VertexArray;
				}

				// ---------------------------------------------------------------
				// returns pointer to surface index buffer

				const std::vector<unsigned int> &GetSurfaceIndexBuffer() const
				{
					return SurfaceIndices;
				}

				// array of surfaces

				const std::vector<Surface3d> &GetSurfaceArray() const
				{
					return SurfaceArray;
				}
			
				// ---------------------------------------------------------------
				// closes mesh definition and finalizes mesh data

				void End()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot validate mesh %s is not initted", ResourceFileName.c_str());

					if (Vertices == 0 || Surfaces == 0)
						vml::os::Error("MeshBuilder : Cannot validate, mesh %s has null vertices or surfaces arrays", ResourceFileName.c_str());

					// recompute metrics 

					ComputeMetrics();

					// create surface indices for vbo indexing

					CreateSurfaceIndices();

					// finalize mesh

					vml::bits32::SetToTrue(Flags, FINALIZED);

				}

				// ---------------------------------------------------------------
				// closes mesh definition and finalizes mesh data

				void ForceFlags(unsigned int flags,
								const glm::vec3 &pos = glm::vec3(0, 0, 0),
								const glm::vec3 &rot = glm::vec3(0, 0, 0),
								const glm::vec3 &scale = glm::vec3(1, 1, 1))
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot validate mesh %s is not initted", ResourceFileName.c_str());

					if (Vertices == 0 || Surfaces == 0)
						vml::os::Error("MeshBuilder : Cannot validate, mesh %s has null vertices or surfaces arrays", ResourceFileName.c_str());
				
					bool perfacenormals = vml::bits32::Get(flags, PER_FACE_NORMALS);
					bool sharednormals  = vml::bits32::Get(flags, SHARED_NORMALS);
					bool fittounitobx   = vml::bits32::Get(flags, FIT_TO_UNIT_BOX);
					bool transform      = vml::bits32::Get(flags, VERTICES_TRANSFORMED);
					bool metrics        = vml::bits32::Get(flags, METRICS_COMPUTED);

					if ( perfacenormals && sharednormals )
						vml::os::Error("MeshBuilder : Cannot compute normals fo rmesh %s , choose either per face or share normals", ResourceFileName.c_str());

					if (perfacenormals)
						ComputePerFaceNormals();

					if (sharednormals)
						ComputeSharedNormals();

					if (fittounitobx)
						FitToUnitBox();

					if (transform)
						Transform(pos, rot, scale);
		
					if (metrics)
						ComputeMetrics();
				}

				// ---------------------------------------------------------------
				// add a surface to this mesh
						
				void AddSurface(const glm::ivec3 &vertexindices,unsigned int flags)
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot add surface, mesh %s is not initted", ResourceFileName.c_str());

					// retrieve vertex indices

					int I0 = vertexindices.x;
					int I1 = vertexindices.y;
					int I2 = vertexindices.z;

					if (I0 < 0 || I0 >= Vertices)
						vml::os::Error("MeshBuilder : Out of range vertex indices I0 : %d for mesh : %s", I0, ResourceFileName.c_str());

					if (I1 < 0 || I1 >= Vertices)
						vml::os::Error("MeshBuilder : Out of range vertex indices I1 : %d for mesh : %s", I1, ResourceFileName.c_str());

					if (I2 < 0 || I2 >= Vertices)
						vml::os::Error("MeshBuilder : Out of range vertex indices I2 : %d for mesh : %s", I2, ResourceFileName.c_str());

					//	checks for equal indicies 

					if (I0 == I1 || I1 == I2 || I0 == I2)
					{
						vml::os::Warning("MeshBuilder : Skipping coincident vertex indices I0 : %d , I1 : %d , I2 : %d , for mesh : %s", I0, I1, I2, ResourceFileName.c_str());
						return;
					}

					// retrieve point coordinates and transform into glm vectors

					glm::vec3 V0 = glm::vec3(VertexArray[I0].Pos[0], VertexArray[I0].Pos[1], VertexArray[I0].Pos[2]);
					glm::vec3 V1 = glm::vec3(VertexArray[I1].Pos[0], VertexArray[I1].Pos[1], VertexArray[I1].Pos[2]);
					glm::vec3 V2 = glm::vec3(VertexArray[I2].Pos[0], VertexArray[I2].Pos[1], VertexArray[I2].Pos[2]);
					
					// check equal for points 

					if ((vml::math::ranges::CloseEnough(V0.x, V1.x) &&
						 vml::math::ranges::CloseEnough(V0.y, V1.y) &&
						 vml::math::ranges::CloseEnough(V0.z, V1.z)))
					{
						vml::os::Warning("MeshBuilder : Coincident vertex V0 : %f %f %f , V1 %f %f %f", V0.x, V0.y, V0.z, V1.x, V1.y, V1.z);
						return;
					}

					if ((vml::math::ranges::CloseEnough(V1.x, V2.x) &&
						 vml::math::ranges::CloseEnough(V1.y, V2.y) &&
						 vml::math::ranges::CloseEnough(V1.z, V2.z)))
					{
						vml::os::Warning("MeshBuilder : Coincident vertex V1 : %f %f %f , V2 %f %f %f", V1.x, V1.y, V1.z, V2.x, V2.y, V2.z);
						return;
					}

					if ((vml::math::ranges::CloseEnough(V0.x, V2.x) &&
						 vml::math::ranges::CloseEnough(V0.y, V2.y) &&
						 vml::math::ranges::CloseEnough(V0.z, V2.z)))
					{
						vml::os::Warning("MeshBuilder : Coincident vertex V0 : %f %f %f , V2 %f %f %f", V0.x, V0.y, V0.z, V2.x, V2.y, V2.z);
						return;
					}
					
					// if we get here triangle is not degenerated
					// so we can create a new surface and insert into the
					// surface array 
					// retrieve adjacency indices

					SurfaceArray.emplace_back( CreateSurface(Surfaces, V0, V1, V2, I0, I1, I2, flags) );

					Surfaces++;

				}
								
				// ---------------------------------------------------------------
				// vertex ,normal and color adding

				void AddVertex(const glm::vec3 &p,
							   const glm::vec3 &n,
							   const glm::vec2 &uv = glm::vec2(0,0),
							   const glm::vec4 &c =  glm::vec4(1,1,1,1))
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot add vertex, mesh %s is not initted", ResourceFileName.c_str());

					// push new vertex structure into vertex array
					
					Vertex3d v;
					
					v.Pos[0] = p[0];
					v.Pos[1] = p[1];
					v.Pos[2] = p[2];
					v.Pos[3] = 1.0f;

					v.Normal[0] = n[0];
					v.Normal[1] = n[1];
					v.Normal[2] = n[2];

					v.UV[0] = uv[0];
					v.UV[1] = uv[1];

					v.Color[0] = c[0];
					v.Color[1] = c[1];
					v.Color[2] = c[2];
					v.Color[3] = c[3];
					
					VertexArray.emplace_back (v);

					// increase vertex counter

					Vertices++;

				}

				// ---------------------------------------------------------------
				// begin mesh definition

				void Begin()
				{
					Surfaces = 0;
					Vertices = 0;
					Indices = 0;
					Flags = 0;
					Radius = 0;
					BoundingBoxMin = glm::vec3(0, 0, 0);
					BoundingBoxMax = glm::vec3(0, 0, 0);
					BoundingBoxExtents = glm::vec3(0, 0, 0);
					VertexArray.clear();
					SurfaceArray.clear();
					SurfaceIndices.clear();
					vml::bits32::SetToTrue(Flags, INITTED);
				}

				// ---------------------------------------------------------------
				// tranform object
				// this function transforms directly the mesh definition
				// often is usefull to modify the mesh' s geometry 
				// for example after importing , this is not
				// a rednering pipeline tranformation, this is a 
				// direct modification of mesh's geometry

				void Transform(const glm::vec3 &pos, const glm::vec3 &rot, const glm::vec3 &scale)
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder: Cannot transform, mesh %s is not initted", ResourceFileName.c_str());

					float sx = sin(rot.x*vml::math::DEGTORAD);
					float sy = sin(rot.y*vml::math::DEGTORAD);
					float sz = sin(rot.z*vml::math::DEGTORAD);
					float cx = cos(rot.x*vml::math::DEGTORAD);
					float cy = cos(rot.y*vml::math::DEGTORAD);
					float cz = cos(rot.z*vml::math::DEGTORAD);

					// get parent matrix pointer

					float M[16];

					// compute model matrix

					M[0] = (cy*cz)*scale.x;
					M[1] = (cy*sz)*scale.x;
					M[2] = (-sy)*scale.x;
					M[3] = 0;
					M[4] = (sx*sy*cz - cx * sz)*scale.y;
					M[5] = (sx*sy*sz + cx * cz)*scale.y;
					M[6] = (sx*cy)*scale.y;
					M[7] = 0;
					M[8] = (cx*sy*cz + sx * sz)*scale.z;
					M[9] = (cx*sy*sz - sx * cz)*scale.z;
					M[10] = (cx*cy)*scale.z;
					M[11] = 0;
					M[12] = pos.x;
					M[13] = pos.y;
					M[14] = pos.z;
					M[15] = 1;

					std::vector<Vertex3d> p = VertexArray;

					for (size_t i = 0; i < Vertices; ++i)
					{
						p[i].Pos[0] = VertexArray[i].Pos[0] * M[0] + VertexArray[i].Pos[1] * M[4] + VertexArray[i].Pos[2] * M[ 8] + M[12];
						p[i].Pos[1] = VertexArray[i].Pos[0] * M[1] + VertexArray[i].Pos[1] * M[5] + VertexArray[i].Pos[2] * M[ 9] + M[13];
						p[i].Pos[2] = VertexArray[i].Pos[0] * M[2] + VertexArray[i].Pos[1] * M[6] + VertexArray[i].Pos[2] * M[10] + M[14];

						p[i].Normal[0] = VertexArray[i].Normal[0] * M[0] + VertexArray[i].Normal[1] * M[4] + VertexArray[i].Normal[2] * M[ 8] + M[12];
						p[i].Normal[1] = VertexArray[i].Normal[0] * M[1] + VertexArray[i].Normal[1] * M[5] + VertexArray[i].Normal[2] * M[ 9] + M[13];
						p[i].Normal[2] = VertexArray[i].Normal[0] * M[2] + VertexArray[i].Normal[1] * M[6] + VertexArray[i].Normal[2] * M[10] + M[14];

						float denum = 1.0f / sqrtf(p[i].Normal[0] * p[i].Normal[0] + p[i].Normal[1] * p[i].Normal[1] + p[i].Normal[2] * p[i].Normal[2]);

						p[i].Normal[0] *= denum;
						p[i].Normal[1] *= denum;
						p[i].Normal[2] *= denum;

					}
				
					//vml::Message::Warning("ciao");

					VertexArray = p;

					vml::bits32::SetToTrue(Flags, VERTICES_TRANSFORMED);

					// recompute metrics

					ComputeMetrics();

				}
				
				// ---------------------------------------------------------------
				// save mesh given current path

				void Save()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot save, mesh %s is not initted", ResourceFileName.c_str());

					FILE * stream;

					errno_t err = fopen_s(&stream, ResourceFileName.c_str(), "wb");

					if (err == 0)
					{

						// save number of vertices

						fwrite(&Vertices, sizeof(unsigned int), 1, stream);

						// save vertices

						for (size_t i = 0; i < Vertices; ++i)
						{
							fwrite(&VertexArray[i].Pos, sizeof(float), 4, stream);
							fwrite(&VertexArray[i].Normal, sizeof(float), 3, stream);
							fwrite(&VertexArray[i].UV, sizeof(float), 2, stream);
							fwrite(&VertexArray[i].Color, sizeof(float), 4, stream);
						}

						// save surfaces

						fwrite(&Surfaces, sizeof(unsigned int), 1, stream);

						for (size_t i = 0; i < Surfaces; ++i)
						{
							int i1 = SurfaceArray[i].I1;
							int i2 = SurfaceArray[i].I2;
							int i3 = SurfaceArray[i].I3;
							unsigned int flags = SurfaceArray[i].Flags;

							fwrite(&(i1), sizeof(int), 1, stream);
							fwrite(&(i2), sizeof(int), 1, stream);
							fwrite(&(i3), sizeof(int), 1, stream);
							fwrite(&(flags), sizeof(unsigned int), 1, stream);
						}

						// save surfaces indices

						fwrite(&Indices, sizeof(unsigned int), 1, stream);

						fwrite(&SurfaceIndices[0], sizeof(unsigned int), Indices, stream);

						// save metrics

						fwrite(&BoundingBoxMin, sizeof(float), 3, stream);
						fwrite(&BoundingBoxMax, sizeof(float), 3, stream);
						fwrite(&Radius, sizeof(float), 1, stream);

						// save flags

						fwrite(&Flags, sizeof(unsigned int), 1, stream);

						// Close stream if it is not NULL 

						if (fclose(stream) != 0)
							vml::os::Error("MeshBuilder : Cannot close mesh file ' %s '", ResourceFileName.c_str());

					}
					else
					{
						vml::os::Error("MeshBuilder : Cannot save mesh ' %s ' ( error code : %d )", ResourceFileName.c_str(), err);
					}

				}

				// ---------------------------------------------------------------
				// load mesh , path is embedded into filename ,no args needed

				bool Load(const std::string &resourcefilename)
				{
					std::string FileName = vml::strings::StringUtils::TrimAndLower(resourcefilename);

					std::string Ext = vml::strings::SplitPath::GetExtension(FileName).c_str();
					
					if (Ext != "3df")
						vml::os::Error("MeshBuilder : Wrong extension ' %s '", FileName.c_str());

					//	 vml::Message::Trace(L"%s\n",vml::strings::convert::ToWString(ResourceFileName).c_str());

					FILE *stream;

					// models are loaded according to the model's path

					errno_t err = fopen_s(&stream, FileName.c_str(), "rb");

					if (err == 0)
					{
						
						int i;
						unsigned int flags;
						unsigned int vertices;
						unsigned int surfaces;
						unsigned int indices;
						unsigned int p1, p2, p3;
						float p[4];
						float n[3];
						float c[4];
						float t[2];
						float radius;
						float Min[4];
						float Max[4];

						// clean data

						ReleaseAll();

						// sets filename 
						// becasue the release all function clears everything

						ResourceFileName = FileName;
						ResourceFileNameExt = Ext;

						// initialized mesh

						Begin();
						
						 // read number of vertices

						fread(&vertices, sizeof(unsigned int), 1, stream);

						// Message::Trace("vertices: %d\n",vertices);

						for (i = 0; i < vertices; i++)
						{

							fread(&p, sizeof(float), 4, stream);
							fread(&n, sizeof(float), 3, stream);
							fread(&t, sizeof(float), 2, stream);
							fread(&c, sizeof(float), 4, stream);

							//  Message::Trace("%d v( %f %f %f %f ) , n( %f %f %f ) , t ( %f %f ) , c( %f %f %f %f )\n",i,
							//				   p[0] , p[1]  , p[2] , p[3],
							//				   n[0] , n[1]  , n[2] ,
							//				   t[0] , t[1] ,
							//				   c[0] , c[1]  , c[2] , c[3] );

							AddVertex(glm::vec3(p[0], p[1], p[2]),
									  glm::vec3(n[0], n[1], n[2]),
									  glm::vec2(t[0], t[1]),
									  glm::vec4(c[0], c[1], c[2], c[3]));

						}
						
						// read surfaces

						fread(&surfaces, sizeof(unsigned int), 1, stream);

						// Message::Trace("surfaces: %d\n",surfaces );

						for (i = 0; i < surfaces; i++)
						{

							fread(&p1, sizeof(unsigned int), 1, stream);
							fread(&p2, sizeof(unsigned int), 1, stream);
							fread(&p3, sizeof(unsigned int), 1, stream);
							fread(&flags, sizeof(unsigned int), 1, stream);

							//   Message::Trace("%d : p1 %d p2 %d p3 %d, p12 %d p23 %d p31 %d bitflag %d\n",i,p1,p2,p3,p12,p23,p31,flags );

							 AddSurface(glm::ivec3(p1, p2, p3),flags);
						}
						
						// read surface indices for vbo indexing

						fread(&indices, sizeof(unsigned int), 1, stream);

						//   Message::Trace("indices: %d\n",indices );

						Indices = indices;

						SurfaceIndices.resize(indices);

						fread(&SurfaceIndices[0], sizeof(unsigned int), indices, stream);
						
						// read metrics

						fread(&Min, sizeof(float), 3, stream);
						fread(&Max, sizeof(float), 3, stream);
						fread(&radius, sizeof(float), 1, stream);

						//read mesh flags

						fread(&flags, sizeof(unsigned int), 1, stream);

						// fill metrics data

						BoundingBoxMin = glm::vec3(Min[0], Min[1], Min[2]);
						BoundingBoxMax = glm::vec3(Max[0], Max[1], Max[2]);
						BoundingBoxExtents = BoundingBoxMax - BoundingBoxMin;
						Radius = radius;

						Flags = flags;

						if ( Vertices<=0 || Surfaces <=0 ) 
							vml::os::Error("MeshBuilder : Cannot validate %s", ResourceFileName.c_str());

						vml::bits32::SetToTrue(Flags, FINALIZED);
						
						// close stream

						if (fclose(stream) != 0)
							vml::os::Error("MeshBuilder : Cannot close %s", ResourceFileName.c_str());
						
						return true;
					}
					else
					{
						vml::os::Error("MeshBuilder : Cannot load mesh ' %s ' ( error code : %d )", FileName.c_str(), err);
					}

					return false;
				}

				// ---------------------------------------------------------------
				// dump to string

				const std::string DumpMeshDataToString()
				{
					std::string text;

					text = "MeshBuilder *Mesh = new MeshBuilder(\"" + ResourceFileName+"\");\n";
					text += "Mesh->Begin();\n";

					for (size_t i = 0; i < Vertices; ++i)
					{

						float x = VertexArray[i].Pos[0];
						float y = VertexArray[i].Pos[1];
						float z = VertexArray[i].Pos[2];
						float w = VertexArray[i].Pos[3];

						float nx = VertexArray[i].Normal[0];
						float ny = VertexArray[i].Normal[1];
						float nz = VertexArray[i].Normal[2];

						float u = VertexArray[i].UV[0];
						float v = VertexArray[i].UV[1];

						text += vml::strings::StringFormat::Text("Mesh->AddVertex( glm::vec3( {0} , {1} , {2} ),glm::vec3( {3} , {4} , {5} ),glm::vec2 ( {6} ,{7}) );\n", x, y, z, nx, ny, nz, u, v);
						
					}

					for (size_t i = 0; i < Surfaces; ++i)
					{
						int i1 = SurfaceArray[i].I1;
						int i2 = SurfaceArray[i].I2;
						int i3 = SurfaceArray[i].I3;

						text += vml::strings::StringFormat::Text("Mesh->AddSurface(glm::ivec3( {0} , {1} , {2} ) );\n", i1, i2, i3);
					}

					text += "Mesh->End();\n";
					text += "Mesh->Save();\n";
					text += "delete Mesh;\n";

					return text;
				}

				// ---------------------------------------------------------------
				// dumps mesh data to file 

				void DumpMeshDataToFile(const std::string &filename)
				{
					std::string FileName = vml::strings::StringUtils::TrimAndLower(filename);
					std::ofstream stream;
					stream.open(FileName);
					stream << DumpMeshDataToString().c_str();
					stream.close();
				}

				// ---------------------------------------------------------------
				// dumps mesh data to file 

				void DumpMeshInfoToFile(const std::string &filename)
				{
					std::string FileName = vml::strings::StringUtils::TrimAndLower(filename);
					std::ofstream stream;
					stream.open(FileName);
					stream << DumpMeshInfoToString().c_str();
					stream.close();
				}
				
				// ---------------------------------------------------------------
				// dumps mesh flags

				const std::string DumpMeshInfoToString()
				{
					if (!vml::bits32::Get(Flags, INITTED))
						vml::os::Error("MeshBuilder : Cannot dump, mesh %s is not initted", ResourceFileName.c_str());

					// dump mesh

					std::string text = vml::strings::StringFormat::Text("FileName : {0}\n", ResourceFileName.c_str());

					if (vml::bits32::Get(Flags, INITTED)) text += "Initted : yes\n";
					else text += "Initted : no\n";

					text += vml::strings::StringFormat::Text("Vertices : {0}\n", Vertices);
					text += vml::strings::StringFormat::Text("Surfaces : {0}\n", Surfaces);
					text += vml::strings::StringFormat::Text("Indices  : {0}\n", Indices);
					text += vml::strings::StringFormat::Text("Bounding box minimum : {0} , {1} , {2}\n", BoundingBoxMin[0], BoundingBoxMin[1], BoundingBoxMin[2]);
					text += vml::strings::StringFormat::Text("Bounding box maximum : {0} , {1} , {2}\n", BoundingBoxMax[0], BoundingBoxMax[1], BoundingBoxMax[2]);
					text += vml::strings::StringFormat::Text("Bounding box extents : {0} , {1} , {2}\n", BoundingBoxExtents[0], BoundingBoxExtents[1], BoundingBoxExtents[2]);
					text += vml::strings::StringFormat::Text("Radius : {0}\n", Radius);

					if (vml::bits32::Get(Flags, VERTICES_TRANSFORMED))
						text += "Vertices transformed\n";

					if (vml::bits32::Get(Flags, FIT_TO_UNIT_BOX))
						text += "Fit to unit box\n";

					if (vml::bits32::Get(Flags, METRICS_COMPUTED))
						text += "Metrics computed\n";

					if (vml::bits32::Get(Flags, PER_FACE_NORMALS))
						text += "Normals: Per face\n";

					if (vml::bits32::Get(Flags, SHARED_NORMALS))
						text += "Normals: Shared vertices";

					text += vml::strings::StringFormat::Text("Bitflag array: {0}\n", Flags);

					if (vml::bits32::Get(Flags, FINALIZED))
						text += "Mesh is finalized: yes\n";
					else
						text += "Mesh is finalized : no\n";

					return text;
				}

				// ---------------------------------------------------------------
				// constructors / destructors

				MeshBuilder(const std::string &resourcefilename)
				{
					Surfaces		   = 0;
					Vertices		   = 0;
					Indices			   = 0;
					Flags			   = 0;
					Radius			   = 0;
					TriangleAdjacency  = nullptr;
					BoundingBoxMin	   = glm::vec3(0, 0, 0);
					BoundingBoxMax	   = glm::vec3(0, 0, 0);
					BoundingBoxExtents = glm::vec3(0, 0, 0);
					ResourceFileName   = vml::strings::StringUtils::TrimAndLower(resourcefilename);
					ResourceFileNameExt = vml::strings::SplitPath::GetExtension(ResourceFileName).c_str();
					if (ResourceFileNameExt != "3df")
						vml::os::Error("MeshBuilder : Wrong extension ' %s '", ResourceFileName.c_str());
				}

				MeshBuilder()
				{
					Surfaces			= 0;
					Vertices			= 0;
					Indices				= 0;
					Flags				= 0;
					Radius				= 0;
					VertexBufferObject  = 0;
					IndexBufferObject   = 0;
					TriangleAdjacency   = nullptr;
					BoundingBoxMin      = glm::vec3(0, 0, 0);
					BoundingBoxMax      = glm::vec3(0, 0, 0);
					BoundingBoxExtents  = glm::vec3(0, 0, 0);
					ResourceFileName    = "";
					ResourceFileNameExt = "";
				}

				// destructor

				~MeshBuilder()
				{
					ReleaseAll();
				}
		
		};	
			
	} // end of meshes namespace

} // end of vml namespace



