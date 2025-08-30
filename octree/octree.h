#pragma once

#include <vml/octree/octreeutils.h>
#include <vml\math\3d\aobbox.h>

//////////////////////////////////////////////////////////////
//	octree

namespace vml
{
	namespace octree
	{
				////////////////////////////////////////////////////////////////////////////
				//

				class OctreeCollisionSurface
				{

					public:

						glm::vec3 P0;
						glm::vec3 P1;
						glm::vec3 P2;
						glm::vec3 N;
						bool	  Visited;

						// ------------------------------------------------------------
						// ctor / dtor

						OctreeCollisionSurface(const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &n)
						{
							Visited = false;
							P0 = p0;
							P1 = p1;
							P2 = p2;
							N  = n;
						}

						OctreeCollisionSurface()
						{
							Visited = false;
							P0 = glm::vec3(0, 0, 0);
							P1 = glm::vec3(0, 0, 0);
							P2 = glm::vec3(0, 0, 0);
							N  = glm::vec3(0, 0, 0);
						}

						~OctreeCollisionSurface()
						{}
				};

				////////////////////////////////////////////////////////////////////////////
				//

				class CollisionGridCell
				{

					public:

						// -------------------------------------------------------------

						glm::vec3							 BoundingBoxMin;								// bounding box minimum position
						glm::vec3							 BoundingBoxMax;								// bounding box maximum position
						glm::vec3							 BoundingBoxCenter;								// bounding box center
						glm::vec3							 BoundingBoxHalfExtents;						// bounding box half extents
						std::vector<OctreeCollisionSurface*> CollisionSurfaces;

						// -------------------------------------------------------------

						const glm::vec3 &GetBoundingBoxMin()         const { return BoundingBoxMin; }
						const glm::vec3 &GetBoundingBoxMax()         const { return BoundingBoxMax; }
						const glm::vec3 &GetBoundingBoxHalfExtents() const { return BoundingBoxHalfExtents; }
						const glm::vec3 &GetBoundingBoxCenter()      const { return BoundingBoxCenter; }

						// -------------------------------------------------------------
						// draw axis oriented node bounding box

						void DrawAABBox(const glm::vec4 &col, vml::views::View *view, bool drawpoints = true)
						{
							vml::DebugRender.DrawAABBox(view,BoundingBoxMin, BoundingBoxMax,col, drawpoints);
						}

						// -------------------------------------
						// ctor / dtor

						CollisionGridCell() 
						{
							BoundingBoxMin          = glm::vec3(0, 0, 0);
							BoundingBoxMax          = glm::vec3(0, 0, 0);
							BoundingBoxCenter       = glm::vec3(0, 0, 0);
							BoundingBoxHalfExtents  = glm::vec3(0, 0, 0);
						}

						~CollisionGridCell() 
						{
						}

				};

				////////////////////////////////////////////////////////////////////////////
				//
				
				class CollisionGrid
				{
					private:

						glm::vec3		   BoundingBoxMin;			// bounding box minimum position
						glm::vec3		   BoundingBoxMax;			// bounding box maximum position
						glm::vec3		   GridDelta;
						int				   GridSize;
						int				   CellSCount;
						CollisionGridCell *Cells;

					public:
					
						// ----------------------------------

						const glm::vec3   &GetBoundingBoxMin() const { return BoundingBoxMin; }
						const glm::vec3   &GetBoundingBoxMax() const { return BoundingBoxMax; }
						const glm::vec3   &GetGridDelta() const { return GridDelta; }
						int				   GetGridSize() const { return GridSize; }
						int				   GetCellSCount() const { return CellSCount; }
						CollisionGridCell *GetCell(int i) const { return &Cells[i]; }

						// ----------------------------------

						int GetCellAddress(int i, int j, int k)
						{
							return i + j * GridSize + k * GridSize * GridSize;
						}

						// ----------------------------------
						
						const glm::vec3 MapPointToCell(const glm::vec3 &p)
						{
							return (p - BoundingBoxMin) / GridDelta;
						}

						// ----------------------------------
						
						void DrawCellCollisionSurfaces(int i, int j, int k, 
													   vml::views::View *view)
						{
							int address = i + j * GridSize + k * GridSize * GridSize;

							CollisionGridCell *cell = &Cells[address];
							
							for (size_t i = 0; i < cell->CollisionSurfaces.size(); ++i)
							{

								vml::DebugRender.DrawTriangle(view,
															  cell->CollisionSurfaces[i]->P0,
															  cell->CollisionSurfaces[i]->P1,
															  cell->CollisionSurfaces[i]->P2,
															  vml::colors::Grey);
													  
							}
						}

						// ----------------------------------
						// create collision grid

						void Go(const glm::vec3 &boundingboxmin, 
							    const glm::vec3 &boundingboxmax, 
							    const int gridsize,
								std::vector<OctreeCollisionSurface> &collisionsurfaces)
						{

							BoundingBoxMin         = boundingboxmin;
							BoundingBoxMax         = boundingboxmax;
							GridSize			   = gridsize;
							CellSCount             = GridSize * GridSize * GridSize;
							GridDelta              = (BoundingBoxMax - BoundingBoxMin) / (float)GridSize;
							
							// alloctae cells

							Cells = new CollisionGridCell[CellSCount];

							// create grid of cells

							glm::vec3 p0 = BoundingBoxMin;
							
							size_t cellcount = 0;

							float eps = 0.001f;

							glm::vec3 thickness=glm::vec3(eps, eps, eps);

							for (size_t k = 0; k < gridsize; ++k)
							{

								for (size_t j = 0; j < gridsize; ++j)
								{

									for (size_t i = 0; i < gridsize; ++i)
									{

										Cells[cellcount].BoundingBoxMin.x = p0.x + i * GridDelta.x;
										Cells[cellcount].BoundingBoxMin.y = p0.y + j * GridDelta.y;
										Cells[cellcount].BoundingBoxMin.z = p0.z + k * GridDelta.z;

										Cells[cellcount].BoundingBoxMax.x = Cells[cellcount].BoundingBoxMin.x + GridDelta.x;
										Cells[cellcount].BoundingBoxMax.y = Cells[cellcount].BoundingBoxMin.y + GridDelta.y;
										Cells[cellcount].BoundingBoxMax.z = Cells[cellcount].BoundingBoxMin.z + GridDelta.z;

										Cells[cellcount].BoundingBoxCenter      = (Cells[cellcount].BoundingBoxMax + Cells[cellcount].BoundingBoxMin)*0.5f;
										Cells[cellcount].BoundingBoxHalfExtents = (Cells[cellcount].BoundingBoxMax - Cells[cellcount].BoundingBoxMin)*0.5f+ thickness;
										
										glm::vec3 o = Cells[cellcount].BoundingBoxCenter;

										cellcount++;
								
									}
							
								}
							
							}

							// store collision surfaces for each grid cell

							for (size_t k = 0; k < gridsize; ++k)
							{

								for (size_t j = 0; j < gridsize; ++j)
								{

									for (size_t i = 0; i < gridsize; ++i)
									{

										// get cell address

										int address= i + j * GridSize + k * GridSize * GridSize;

										glm::vec3 bmin        = Cells[address].BoundingBoxMin;
										glm::vec3 bmax        = Cells[address].BoundingBoxMax;
										glm::vec3 center      = Cells[address].BoundingBoxCenter;
										glm::vec3 halfextents = Cells[address].BoundingBoxHalfExtents;

										// check collision surface triangles for each cell 
										// and store a pointer if a cell intersect a triangle

										// enlarging node bounding box by an epsilon to prevent
										// faces being considered out when they are lying on 
										// the bounding box planes

										glm::vec3 u = bmin - center;
										glm::vec3 v = bmax - center;

										float thickness = 0.1f;

										u = glm::normalize(u);
										v = glm::normalize(v);

										bmin += u * thickness;
										bmax += v * thickness;

										// check if triangles inside boundng box

										for (size_t p = 0; p < collisionsurfaces.size(); ++p)
										{
											
											glm::vec3 n  = collisionsurfaces[p].N;
											glm::vec3 p0 = collisionsurfaces[p].P0;
											glm::vec3 p1 = collisionsurfaces[p].P1;
											glm::vec3 p2 = collisionsurfaces[p].P2;

											// build a bounding box for this triangle
											// if triangle is entirely inside the bounding box
											// add it to the surface list, else 
											// clip it against bounding box

											glm::vec3 tribmin = p0;

											if (p1.x <= tribmin.x) tribmin.x = p1.x;
											if (p2.x <= tribmin.x) tribmin.x = p2.x;
											if (p1.y <= tribmin.y) tribmin.y = p1.y;
											if (p2.y <= tribmin.y) tribmin.y = p2.y;
											if (p1.z <= tribmin.z) tribmin.z = p1.z;
											if (p2.z <= tribmin.z) tribmin.z = p2.z;

											glm::vec3 tribmax = p0;

											if (p1.x >= tribmax.x) tribmax.x = p1.x;
											if (p2.x >= tribmax.x) tribmax.x = p2.x;
											if (p1.y >= tribmax.y) tribmax.y = p1.y;
											if (p2.y >= tribmax.y) tribmax.y = p2.y;
											if (p1.z >= tribmax.z) tribmax.z = p1.z;
											if (p2.z >= tribmax.z) tribmax.z = p2.z;

											int aabboxtest = vml::geo3d::intersections::AABBoxVsAABBox(tribmin, tribmax, bmin, bmax);

											if (aabboxtest == vml::geo3d::intersections::AABBOX_FIRST_INSIDE_SECOND)
											{
												Cells[address].CollisionSurfaces.emplace_back(&collisionsurfaces[p]);
											}

											if (aabboxtest == vml::geo3d::intersections::AABBOX_INTERSECTED)
											{
												
												if (vml::geo3d::intersections::TriangleVsAABB(center,halfextents, 
																							  collisionsurfaces[p].P0, 
																							  collisionsurfaces[p].P1,
																							  collisionsurfaces[p].P2,
																							  collisionsurfaces[p].N))
												{
													Cells[address].CollisionSurfaces.emplace_back(&collisionsurfaces[p]);
												}
												
											}
											
										}

									}
							
								}
							
							}

						}

						// -------------------------------------

						void DrawGridCell(int i, int j, int k, vml::views::View *view)
						{
							Cells[i + j * GridSize + k * GridSize * GridSize].DrawAABBox(vml::colors::Gray, view);
						}

						// -------------------------------------
						// ctor / dtor

						CollisionGrid()
						{
							BoundingBoxMin = glm::vec3(0, 0, 0);
							BoundingBoxMax = glm::vec3(0, 0, 0);
							GridDelta      = glm::vec3(0, 0, 0);
							GridSize	   = 0;
							CellSCount     = 0;
							Cells		   = nullptr;
						}
						
						~CollisionGrid()
						{
							if (Cells) delete[]Cells;
						}

				};

				////////////////////////////////////////////////////////////////////////////
				//

				class OctTreeNode
				{
					private:
				
						// ---------------------------------------------------------------
						// private data
											   
						glm::vec3						    BoundingBoxMin;				// bounding box minimum position
						glm::vec3						    BoundingBoxMax;				// bounding box maximum position
						glm::vec3						    BoundingBoxCenter;			// bounding box center
						glm::vec3						    BoundingBoxHalfExtents;		// bounding box half extents
						glm::vec3						    AlignedBoundingBox[8];		// aligned bounding box vertices
						glm::vec3						    OrientedBoundingBox[8];		// oriented bounding box vertices
						std::vector<vml::meshes::Vertex3d>  VertexArray;				// vertex array
						std::vector<OctTreeSurface>		    SurfaceArray;				// surfae array
						std::vector<size_t>				    IndexArray;					// index array
						float							    Width;						// node width
						float							    Height;						// node height
						float							    Depth;						// node depth
						OctTreeNode						   *Parent;						// parent node
						OctTreeNode						   *Child[8];					// child nodes
						int								    Visible;					// visibility flag
						GLuint							    VAOid;						// vertex array object id
						size_t							    VAOIndices;					// vao indices
						GLuint							    VertexBufferObject;			// vertex buffer object
						GLuint							    IndexBufferObject;			// surface index buffer object
						size_t							    Vertices;					// vertices number
						size_t							    Surfaces;					// surfaces count
						size_t							    Id;							// node id
						bool							    Leaf;						// node is a leaf if it contains rendering data
						const float						   *Mptr;						// model matrix pointer
						const float						   *Vptr;						// model matrix pointer
						const float						   *P;							// model matrix pointer
						const float						   *MV;							// model * view matrix pointer
						const float						   *MVP;						// model * view * projection matrix pointer
						const float						   *N;							// normal matrix pointer

						// ----------------------------------------------------------------
						// create a veertex3d point from glm::vec3 point

						vml::meshes::Vertex3d SetPoint(const glm::vec3 &p)
						{
							vml::meshes::Vertex3d v;
							v.Pos[0]     = p.x;		v.Pos[1]     = p.y;		v.Pos[2]      = p.z;	v.Pos[3]      = 1;
							v.Normal[0]  = 0;		v.Normal[1]  = 0;		v.Normal[2]   = 0;
							v.UV[0]      = 0;		v.UV[1]      = 0;
							v.Color[0]   = 0;		v.Color[1]   = 0;		v.Color[2]    = 0;		v.Color[3]    = 1;
							v.Padding[0] = 0;		v.Padding[1] = 0;		v.Padding[2]  = 0;		v.Padding[3]  = 0;
							v.Padding[4] = 0;		v.Padding[5] = 0;		v.Padding[6]  = 0;		v.Padding[7]  = 0;
							v.Padding[8] = 0;		v.Padding[9] = 0;		v.Padding[10] = 0;		v.Padding[11] = 0;
							return v;
						}

						// ------------------------------------------------------------------------------
						//

						void CreateNodeArrays(const std::vector<vml::meshes::Vertex3d> &sourcevertexlist)
						{
							Surfaces = SurfaceArray.size();

							VertexArray.clear();

							for (size_t i = 0; i < Surfaces; ++i)
							{

								// surface indices point to global vertex array

								int i1 = SurfaceArray[i].GetI1();
								int i2 = SurfaceArray[i].GetI2();
								int i3 = SurfaceArray[i].GetI3();

								// once we put source vertex in the node 
								// we need to reindex the surface so 
								// surfaces indices point to node vertex array
								// and not to the global vertex array
	
								VertexArray.emplace_back(sourcevertexlist[i1]);
								VertexArray.emplace_back(sourcevertexlist[i2]);
								VertexArray.emplace_back(sourcevertexlist[i3]);

								size_t n = VertexArray.size();

								// remap surfaces indices

								SurfaceArray[i].SetI1(n - 3);
								SurfaceArray[i].SetI2(n - 2);
								SurfaceArray[i].SetI3(n - 1);

							}

							Vertices = VertexArray.size();

							// cmopute per vertex normals 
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
								int p1 = SurfaceArray[i].GetI1();
								int p2 = SurfaceArray[i].GetI2();
								int p3 = SurfaceArray[i].GetI3();

								const glm::vec3 &n = SurfaceArray[i].GetNormal();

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

								if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = 1.0f / vml::math::EPSILON;
									else d = 1.0f / d;

								VertexArray[i].Normal[0] *= d;
								VertexArray[i].Normal[1] *= d;
								VertexArray[i].Normal[2] *= d;
							}

							// remove redundant vertices here
							/*
							OctTreeGrid3D Grid3d;

							int oldVertices = Vertices;

							Grid3d.Go(BoundingBoxMin, BoundingBoxMax, VertexArray, SurfaceArray);
							
							Vertices = VertexArray.size();

							float gain = (float)(oldVertices - VertexArray.size())*100.0f / (float)(oldVertices);
							*/
							// create array indices for vbo

							IndexArray.resize(Surfaces * 3);

							for (size_t i = 0; i < Surfaces; ++i)
							{
								IndexArray[i * 3    ] = SurfaceArray[i].GetI1();
								IndexArray[i * 3 + 1] = SurfaceArray[i].GetI2();
								IndexArray[i * 3 + 2] = SurfaceArray[i].GetI3();
							}

							//vml::os::Trace("New Node Id : %d Surfaces : %d Vertices : %d Indices %d gain (%f )\n", Id, SurfaceArray.size(), VertexArray.size(), IndexArray.size(),gain);

						}

						// ----------------------------------------------------------------
						// intersect mesh' triangles with each cell

						void ClipTrianglesInNode(std::vector<vml::meshes::Vertex3d> &sourcevertexarray, const std::vector<OctTreeSurface> &sourcetrianglearray)
						{
							std::vector<OctTreeSurface> desttrianglearray;

							glm::vec3 bmin = BoundingBoxMin;
							glm::vec3 bmax = BoundingBoxMax;

							// enlarging node bounding box by an epsilon to prevent
							// faces being considered out when they are lying on 
							// the bounding box planes

							glm::vec3 u = bmin - BoundingBoxCenter;
							glm::vec3 v = bmax - BoundingBoxCenter;

							float thickness = 0.01f;

							u = glm::normalize(u);
							v = glm::normalize(v);

							bmin += u * thickness;
							bmax += v * thickness;

							// check if triangles inside boundng box

							for (size_t p = 0; p < sourcetrianglearray.size(); ++p)
							{
								
								int result = sourcetrianglearray[p].IntersectionFlag;

								if (result == vml::geo3d::intersections::AABBOX_FIRST_INSIDE_SECOND)
								{

									// triangle is totally inside the bounding box

									desttrianglearray.emplace_back(sourcetrianglearray[p]);

								}
								else if (result == vml::geo3d::intersections::AABBOX_INTERSECTED)
								{

									int i = sourcetrianglearray[p].GetI1();
									int j = sourcetrianglearray[p].GetI2();
									int k = sourcetrianglearray[p].GetI3();

									glm::vec3 p0(sourcevertexarray[i].Pos[0], sourcevertexarray[i].Pos[1], sourcevertexarray[i].Pos[2]);
									glm::vec3 p1(sourcevertexarray[j].Pos[0], sourcevertexarray[j].Pos[1], sourcevertexarray[j].Pos[2]);
									glm::vec3 p2(sourcevertexarray[k].Pos[0], sourcevertexarray[k].Pos[1], sourcevertexarray[k].Pos[2]);

									// clip traingles against the bounding box

									std::vector<glm::vec3> SourcePoints = { p0,p1,p2 };
									std::vector<glm::vec3> DestPoints;

									DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstPlane(SourcePoints, bmax, glm::vec3(1, 0, 0));
									SourcePoints = DestPoints;

									DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstPlane(SourcePoints, bmin, glm::vec3(-1, 0, 0));
									SourcePoints = DestPoints;

									DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstPlane(SourcePoints, bmax, glm::vec3(0, 1, 0));
									SourcePoints = DestPoints;

									DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstPlane(SourcePoints, bmin, glm::vec3(0, -1, 0));
									SourcePoints = DestPoints;

									DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstPlane(SourcePoints, bmax, glm::vec3(0, 0, 1));
									SourcePoints = DestPoints;

									DestPoints = vml::math::geo3d::ClipConvexPolygonAgainstPlane(SourcePoints, bmin, glm::vec3(0, 0, -1));

									// check if we have a valid triangulation

									if (DestPoints.size() > 2)
									{
										// triangulate polygon

										for (size_t s = 1, t = 2; t < DestPoints.size(); ++t, ++s)
										{

											vml::meshes::Vertex3d v0, v1, v2;

											v0 = SetPoint(DestPoints[0]);
											v1 = SetPoint(DestPoints[s]);
											v2 = SetPoint(DestPoints[t]);
											
											// check equal points for degenerated triangles

											unsigned int badtriangle = 0;

											if ((vml::math::ranges::CloseEnough(v0.Pos[0], v1.Pos[0]) &&
												 vml::math::ranges::CloseEnough(v0.Pos[1], v1.Pos[1]) &&
												 vml::math::ranges::CloseEnough(v0.Pos[2], v1.Pos[2])))
											{
												badtriangle |= 1;
											}

											if ((vml::math::ranges::CloseEnough(v1.Pos[0], v2.Pos[0]) &&
												 vml::math::ranges::CloseEnough(v1.Pos[1], v2.Pos[1]) &&
												 vml::math::ranges::CloseEnough(v1.Pos[2], v2.Pos[2])))
											{
												badtriangle |= 2;
											}

											if ((vml::math::ranges::CloseEnough(v2.Pos[0], v0.Pos[0]) &&
												 vml::math::ranges::CloseEnough(v2.Pos[1], v0.Pos[1]) &&
												 vml::math::ranges::CloseEnough(v2.Pos[2], v0.Pos[2])))
											{
												badtriangle |= 4;
											}

											// if triangle is well formed, add it 

											if (!badtriangle)
											{
											
												// add new vertices to the source vertex buffer

												sourcevertexarray.emplace_back(v0);
												sourcevertexarray.emplace_back(v1);
												sourcevertexarray.emplace_back(v2);

												// add new surface

												size_t n = sourcevertexarray.size();

												OctTreeSurface surface(p, n - 3, n - 2, n - 1, DestPoints[0],DestPoints[s],DestPoints[t],sourcetrianglearray[p].GetCollisionFlag());

												desttrianglearray.emplace_back(surface);
								
											}

										}

									}

								}

							}

							// copy dst list into node

							SurfaceArray = desttrianglearray;

							// copy collision surfaces

							for (size_t i = 0; i < SurfaceArray.size(); ++i)
							{
							
								if (SurfaceArray[i].GetCollisionFlag() == 1)
								{
							
									int p1 = SurfaceArray[i].GetI1();
									int p2 = SurfaceArray[i].GetI2();
									int p3 = SurfaceArray[i].GetI3();

									CollisionSurfaces.emplace_back( OctreeCollisionSurface( glm::vec3(sourcevertexarray[p1].Pos[0], sourcevertexarray[p1].Pos[1], sourcevertexarray[p1].Pos[2]),
																							glm::vec3(sourcevertexarray[p2].Pos[0], sourcevertexarray[p2].Pos[1], sourcevertexarray[p2].Pos[2]),
																							glm::vec3(sourcevertexarray[p3].Pos[0], sourcevertexarray[p3].Pos[1], sourcevertexarray[p3].Pos[2]),
																							SurfaceArray[i].GetNormal() ) );
								
								}
							
							}

							// optmize collision surfaces

							ColGrid.Go(BoundingBoxMin, BoundingBoxMax,8,CollisionSurfaces);

						}

						// ---------------------------------------------------------------
						// vbo creation
						
						void CreateVAO()
						{

							// Create the vertex array object for the mesh.
							//
							// The buffer objects that are to be used by the vertex stage of the GL
							// are collected together to form a vertex array object. All state related
							// to the definition of data used by the vertex processor is encapsulated
							// in a vertex array object.
							//
							// Vertex array objects maintain state. Any required vertex and index
							// buffer objects are created and bound to the vertex array object. Then
							// any vertex shader generic shader input variables are mapped to the
							// vertex data stored in the vertex buffer objects bound to the vertex
							// array object. All of this only needs to be done once when using vertex
							// array objects.

							Vertices = VertexArray.size();
							VAOIndices = IndexArray.size();

							Leaf = true;

							// Clear VAO

							if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
							if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
							if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }

							// Create the VAO

							// Map the generic vertex attributes used by the mesh's shader program to
							// the mesh's vertex data stored in the vertex buffer object.

							GLuint AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
							GLuint AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
							GLuint AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
							GLuint AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

							glGenVertexArrays(1, &VAOid);
							glBindVertexArray(VAOid);

							// Create the Vertex Buffer Object

							glGenBuffers(1, &VertexBufferObject);
							glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
							glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

							// Create the Index Buffer Object

							glGenBuffers(1, &IndexBufferObject);
							glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
							glBufferData(GL_ELEMENT_ARRAY_BUFFER, VAOIndices * sizeof(unsigned int), &IndexArray[0], GL_STATIC_DRAW);

							// specify vertex attributes

							glEnableVertexAttribArray(AttributePosition);
							glEnableVertexAttribArray(AttributeNormal);
							glEnableVertexAttribArray(AttributeTexCoord);
							glEnableVertexAttribArray(AttributeColor);

							glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
							glVertexAttribPointer(AttributeNormal, 3, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
							glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
							glVertexAttribPointer(AttributeColor, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

							// unbinds buffers

							glBindVertexArray(0);
							glBindBuffer(GL_ARRAY_BUFFER, 0);
							glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

							// usually we here should  clear data , since we have uploaded to the video card
							// but we need for further computation in the rendergroup node
							
							VertexArray.clear();
							SurfaceArray.clear();
							IndexArray.clear();

						}

					public:

						// ---------------------------------------------------------------
						// enums for node frustum test

						static const unsigned int OUTSIDE     = 0;
						static const unsigned int INSIDE      = 1;
						static const unsigned int INTERSECTED = 2;

						// ---------------------------------------------------------------

						CollisionGrid ColGrid;

						// ----------------------------------------------------------------
						// setters

						void SetChild(int pos, OctTreeNode *child) { Child[pos] = child; }						
						void SetParent(OctTreeNode *parent) { Parent = parent; }

						// ----------------------------------------------------------------
						// getters

						float			  GetWidth()                  const { return Width; }
						float			  GetHeight()                 const { return Height; }
						float			  GetDepth()                  const { return Depth; }
						OctTreeNode      *GetParent()                 const { return Parent; }
						OctTreeNode      *GetChild(size_t pos)        const { return Child[pos]; }
						const glm::vec3  &GetBoundingBoxMin()         const { return BoundingBoxMin; }
						const glm::vec3  &GetBoundingBoxMax()         const { return BoundingBoxMax; }
						const glm::vec3  &GetBoundingBoxHalfExtents() const { return BoundingBoxHalfExtents; }
						const glm::vec3  &GetBoundingBoxCenter()      const { return BoundingBoxCenter; }
						int				  IsVisible()                 const { return Visible; }
						size_t			  GetVerticesCount()          const { return Vertices; }
						size_t			  GetSurfacesCount()          const { return Surfaces; }
						size_t			  GetVAOIndicesCount()        const { return VAOIndices; }
						GLuint			  GetVAOid()                  const { return VAOid; }
						size_t			  GetId()                     const { return Id; }									// Returns node Id				
						bool			  IsLeaf()                    const { return Leaf; }								// Returns true if node is a leaf
						const float		 *GetMptr()                   const { return Mptr; }								// Get model pointer
						const float		 *GetVptr()                   const { return Vptr; }								// view matrix pointer
						const float		 *GetPptr()                   const { return P; }									// projection matrix pointer
						const float		 *GetMVptr()                  const { return MV; }									// model * view matrix pointer
						const float		 *GetMVPptr()                 const { return MVP; }									// model * view * projection matrix pointer
						const float		 *GetNptr()                   const { return N; }									// normal matrix pointer

						std::vector<OctreeCollisionSurface>  CollisionSurfaces;

						// -------------------------------------------------------------
						// transform bounding box

						void TransformBoundingBoxes(const float *m, const float *v, const float *p, const float *n,const float *mv,const float *mvp)
						{
							glm::vec3  Minx, Miny, Minz;
							glm::vec3  Maxx, Maxy, Maxz;

							// compute oriented bounding box
							// the bounding box is computed transforming
							// models' mesh's bounding box by the model's
							// M matrix , which is the T * R * S matrix

							// cache model's M matrix
						
							Vptr   = v;
							P   = p;
							Mptr   = m;
							N   = n;
							MV  = mv;
							MVP = mvp;

							// cache transfomred vertices

							Minx.x = BoundingBoxMin.x*Mptr[0]; Minx.y = BoundingBoxMin.x*Mptr[1]; Minx.z = BoundingBoxMin.x*Mptr[ 2];
							Miny.x = BoundingBoxMin.y*Mptr[4]; Miny.y = BoundingBoxMin.y*Mptr[5]; Miny.z = BoundingBoxMin.y*Mptr[ 6];
							Minz.x = BoundingBoxMin.z*Mptr[8]; Minz.y = BoundingBoxMin.z*Mptr[9]; Minz.z = BoundingBoxMin.z*Mptr[10];

							Maxx.x = BoundingBoxMax.x*Mptr[0]; Maxx.y = BoundingBoxMax.x*Mptr[1]; Maxx.z = BoundingBoxMax.x*Mptr[ 2];
							Maxy.x = BoundingBoxMax.y*Mptr[4]; Maxy.y = BoundingBoxMax.y*Mptr[5]; Maxy.z = BoundingBoxMax.y*Mptr[ 6];
							Maxz.x = BoundingBoxMax.z*Mptr[8]; Maxz.y = BoundingBoxMax.z*Mptr[9]; Maxz.z = BoundingBoxMax.z*Mptr[10];

							// fill models 's axis oriented bounding box
							// the bounding box is composed of 8 vertices
							// organized in a 32 float array

							OrientedBoundingBox[0].x = Minx[0] + Miny[0] + Minz[0] + Mptr[12];
							OrientedBoundingBox[0].y = Minx[1] + Miny[1] + Minz[1] + Mptr[13];
							OrientedBoundingBox[0].z = Minx[2] + Miny[2] + Minz[2] + Mptr[14];

							OrientedBoundingBox[1].x = Maxx[0] + Miny[0] + Minz[0] + Mptr[12];
							OrientedBoundingBox[1].y = Maxx[1] + Miny[1] + Minz[1] + Mptr[13];
							OrientedBoundingBox[1].z = Maxx[2] + Miny[2] + Minz[2] + Mptr[14];

							OrientedBoundingBox[2].x = Maxx[0] + Maxy[0] + Minz[0] + Mptr[12];
							OrientedBoundingBox[2].y = Maxx[1] + Maxy[1] + Minz[1] + Mptr[13];
							OrientedBoundingBox[2].z = Maxx[2] + Maxy[2] + Minz[2] + Mptr[14];

							OrientedBoundingBox[3].x = Minx[0] + Maxy[0] + Minz[0] + Mptr[12];
							OrientedBoundingBox[3].y = Minx[1] + Maxy[1] + Minz[1] + Mptr[13];
							OrientedBoundingBox[3].z = Minx[2] + Maxy[2] + Minz[2] + Mptr[14];

							OrientedBoundingBox[4].x = Minx[0] + Miny[0] + Maxz[0] + Mptr[12];
							OrientedBoundingBox[4].y = Minx[1] + Miny[1] + Maxz[1] + Mptr[13];
							OrientedBoundingBox[4].z = Minx[2] + Miny[2] + Maxz[2] + Mptr[14];

							OrientedBoundingBox[5].x = Maxx[0] + Miny[0] + Maxz[0] + Mptr[12];
							OrientedBoundingBox[5].y = Maxx[1] + Miny[1] + Maxz[1] + Mptr[13];
							OrientedBoundingBox[5].z = Maxx[2] + Miny[2] + Maxz[2] + Mptr[14];

							OrientedBoundingBox[6].x = Minx[0] + Maxy[0] + Maxz[0] + Mptr[12];
							OrientedBoundingBox[6].y = Minx[1] + Maxy[1] + Maxz[1] + Mptr[13];
							OrientedBoundingBox[6].z = Minx[2] + Maxy[2] + Maxz[2] + Mptr[14];

							OrientedBoundingBox[7].x = Maxx[0] + Maxy[0] + Maxz[0] + Mptr[12];
							OrientedBoundingBox[7].y = Maxx[1] + Maxy[1] + Maxz[1] + Mptr[13];
							OrientedBoundingBox[7].z = Maxx[2] + Maxy[2] + Maxz[2] + Mptr[14];
														
							// compute axis aligned bounding box
							// the bounding box is computed searching
							// for the nearest and farthest vertices
							// in the oriented bounding box
							// accordint to vertex ordering, axis are :
							// 0-1 x axis
							// 0-3 y axis
							// 0-4 z axis

							// sets large values for lowest vertex
					
							AlignedBoundingBox[0].x=FLT_MAX;
							AlignedBoundingBox[0].y=FLT_MAX;
							AlignedBoundingBox[0].z=FLT_MAX;
	
							// check for lowest x

							if (OrientedBoundingBox[0].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[0].x;
							if (OrientedBoundingBox[1].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[1].x;
							if (OrientedBoundingBox[2].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[2].x;
							if (OrientedBoundingBox[3].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[3].x;
							if (OrientedBoundingBox[4].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[4].x;
							if (OrientedBoundingBox[5].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[5].x;
							if (OrientedBoundingBox[6].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[6].x;
							if (OrientedBoundingBox[7].x<AlignedBoundingBox[0].x ) AlignedBoundingBox[0].x= OrientedBoundingBox[7].x;
						
							// check for lowest y
	
							if (OrientedBoundingBox[0].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[0].y;						
							if (OrientedBoundingBox[1].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[1].y;						
							if (OrientedBoundingBox[2].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[2].y;						
							if (OrientedBoundingBox[3].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[3].y;						
							if (OrientedBoundingBox[4].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[4].y;						
							if (OrientedBoundingBox[5].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[5].y;						
							if (OrientedBoundingBox[6].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[6].y;						
							if (OrientedBoundingBox[7].y<AlignedBoundingBox[0].y ) AlignedBoundingBox[0].y=OrientedBoundingBox[7].y;						
				
							// check for lowest z
	
							if (OrientedBoundingBox[0].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[0].z;						
							if (OrientedBoundingBox[1].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[1].z;						
							if (OrientedBoundingBox[2].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[2].z;						
							if (OrientedBoundingBox[3].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[3].z;						
							if (OrientedBoundingBox[4].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[4].z;						
							if (OrientedBoundingBox[5].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[5].z;						
							if (OrientedBoundingBox[6].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[6].z;						
							if (OrientedBoundingBox[7].z<AlignedBoundingBox[0].z ) AlignedBoundingBox[0].z=OrientedBoundingBox[7].z;						
			
							// sets large values for higest vertex

							AlignedBoundingBox[7].x=-FLT_MAX;
							AlignedBoundingBox[7].y=-FLT_MAX;
							AlignedBoundingBox[7].z=-FLT_MAX;
	
							// check for highest x
							
							if (OrientedBoundingBox[0].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[0].x;
							if (OrientedBoundingBox[1].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[1].x;
							if (OrientedBoundingBox[2].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[2].x;
							if (OrientedBoundingBox[3].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[3].x;
							if (OrientedBoundingBox[4].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[4].x;
							if (OrientedBoundingBox[5].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[5].x;
							if (OrientedBoundingBox[6].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[6].x;
							if (OrientedBoundingBox[7].x>AlignedBoundingBox[7].x ) AlignedBoundingBox[7].x=OrientedBoundingBox[7].x;
			
							// check for highest y

							if (OrientedBoundingBox[0].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[0].y;						
							if (OrientedBoundingBox[1].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[1].y;						
							if (OrientedBoundingBox[2].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[2].y;						
							if (OrientedBoundingBox[3].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[3].y;						
							if (OrientedBoundingBox[4].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[4].y;						
							if (OrientedBoundingBox[5].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[5].y;						
							if (OrientedBoundingBox[6].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[6].y;						
							if (OrientedBoundingBox[7].y>AlignedBoundingBox[7].y ) AlignedBoundingBox[7].y=OrientedBoundingBox[7].y;						
			
							// check for highest z
			
							if (OrientedBoundingBox[0].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[0].z;
							if (OrientedBoundingBox[1].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[1].z;
							if (OrientedBoundingBox[2].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[2].z;
							if (OrientedBoundingBox[3].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[3].z;
							if (OrientedBoundingBox[4].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[4].z;
							if (OrientedBoundingBox[5].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[5].z;
							if (OrientedBoundingBox[6].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[6].z;
							if (OrientedBoundingBox[7].z>AlignedBoundingBox[7].z ) AlignedBoundingBox[7].z=OrientedBoundingBox[7].z;
			
							// create models's axis aligned bounding box
							// bounding box's extreme are stored in	
							// 0,1,2,3 for the minimum vertex and
							// 28,29,30,31 for the maximum vertex 
							// note that the vertex is expressed in 
							// x,y,z,w componentswhere the w component
							// is set to 1 ( homogeneous coordinates )

							AlignedBoundingBox[1].x=AlignedBoundingBox[7].x;
							AlignedBoundingBox[1].y=AlignedBoundingBox[0].y;
							AlignedBoundingBox[1].z=AlignedBoundingBox[0].z;

							AlignedBoundingBox[2].x=AlignedBoundingBox[7].x;
							AlignedBoundingBox[2].y=AlignedBoundingBox[7].y;
							AlignedBoundingBox[2].z=AlignedBoundingBox[0].z;

							AlignedBoundingBox[3].x=AlignedBoundingBox[0].x;
							AlignedBoundingBox[3].y=AlignedBoundingBox[7].y;
							AlignedBoundingBox[3].z=AlignedBoundingBox[0].z;

							AlignedBoundingBox[4].x=AlignedBoundingBox[0].x;
							AlignedBoundingBox[4].y=AlignedBoundingBox[0].y;
							AlignedBoundingBox[4].z=AlignedBoundingBox[7].z;

							AlignedBoundingBox[5].x=AlignedBoundingBox[7].x;
							AlignedBoundingBox[5].y=AlignedBoundingBox[0].y;
							AlignedBoundingBox[5].z=AlignedBoundingBox[7].z;

							AlignedBoundingBox[6].x=AlignedBoundingBox[0].x;
							AlignedBoundingBox[6].y=AlignedBoundingBox[7].y;
							AlignedBoundingBox[6].z=AlignedBoundingBox[7].z;

							// compute center for axis aligned bounding box

							BoundingBoxCenter.x=(AlignedBoundingBox[7].x+AlignedBoundingBox[0].x)*0.5f;
							BoundingBoxCenter.y=(AlignedBoundingBox[7].y+AlignedBoundingBox[0].y)*0.5f;
							BoundingBoxCenter.z=(AlignedBoundingBox[7].z+AlignedBoundingBox[0].z)*0.5f;

							// compute half extents for axis aligned bounding box

							BoundingBoxHalfExtents.x=(AlignedBoundingBox[7].x-AlignedBoundingBox[0].x)*0.5f;
							BoundingBoxHalfExtents.y=(AlignedBoundingBox[7].y-AlignedBoundingBox[0].y)*0.5f;
							BoundingBoxHalfExtents.z=(AlignedBoundingBox[7].z-AlignedBoundingBox[0].z)*0.5f;

							// set visibile flg initially to outside state

							Visible = OUTSIDE;
						}

						// ------------------------------------------------------------------------------
						// test an object's axis aligned bounding box against the view frustum
						// 0 = out, 1 = in , 2 = intersected

						int TestAABBox(const glm::vec4 *Planes) 
						{
							// cache center position

							float centerx = BoundingBoxCenter.x;
							float centery = BoundingBoxCenter.y;
							float centerz = BoundingBoxCenter.z;

							// cache half extensions

							float extentsx = BoundingBoxHalfExtents.x;
							float extentsy = BoundingBoxHalfExtents.y;
							float extentsz = BoundingBoxHalfExtents.z;

							// performs frustum planes test

							float d, r;

							Visible = INSIDE;

							// left plane

							d = centerx * Planes[0].x + centery * Planes[0].y + centerz * Planes[0].z + Planes[0].w;
							r = extentsx * abs(Planes[0].x) + extentsy * abs(Planes[0].y) + extentsz * abs(Planes[0].z);

							if (d + r < 0) { Visible = OUTSIDE;  return Visible; }		// out
							if (d - r < 0)	Visible = INTERSECTED;						// intersection

							// right plane

							d = centerx * Planes[1].x + centery * Planes[1].y + centerz * Planes[1].z + Planes[1].w;
							r = extentsx * abs(Planes[1].x) + extentsy * abs(Planes[1].y) + extentsz * abs(Planes[1].z);

							if (d + r < 0) { Visible = OUTSIDE;  return Visible; }		// out
							if (d - r < 0)	Visible = INTERSECTED;						// intersection

							// top plane

							d = centerx * Planes[2].x + centery * Planes[2].y + centerz * Planes[2].z + Planes[2].w;
							r = extentsx * abs(Planes[2].x) + extentsy * abs(Planes[2].y) + extentsz * abs(Planes[2].z);

							if (d + r < 0) { Visible = OUTSIDE;  return Visible; }		// out
							if (d - r < 0)	Visible = INTERSECTED;						// intersection

							// bottom plane

							d = centerx * Planes[3].x + centery * Planes[3].y + centerz * Planes[3].z + Planes[3].w;
							r = extentsx * abs(Planes[3].x) + extentsy * abs(Planes[3].y) + extentsz * abs(Planes[3].z);

							if (d + r < 0) { Visible = OUTSIDE;  return Visible; }		// out
							if (d - r < 0)	Visible = INTERSECTED;						// intersection

							// near plane

							d = centerx * Planes[4].x + centery * Planes[4].y + centerz * Planes[4].z + Planes[4].w;
							r = extentsx * abs(Planes[4].x) + extentsy * abs(Planes[4].y) + extentsz * abs(Planes[4].z);

							if (d + r < 0) { Visible = OUTSIDE;  return Visible; }		// out
							if (d - r < 0)	Visible = INTERSECTED;						// intersection

							// far plane

							d = centerx * Planes[5].x + centery * Planes[5].y + centerz * Planes[5].z + Planes[5].w;
							r = extentsx * abs(Planes[5].x) + extentsy * abs(Planes[5].y) + extentsz * abs(Planes[5].z);

							if (d + r < 0) { Visible = OUTSIDE;  return Visible; }		// out
							if (d - r < 0)	Visible = INTERSECTED;						// intersection
							
							return Visible;
						}

						// ----------------------------------------------------------------
						//

						void CreateNode(std::vector<vml::meshes::Vertex3d> &sourcevertexarray, const std::vector<OctTreeSurface> &sourcetrianglearray)
						{
							ClipTrianglesInNode(sourcevertexarray, sourcetrianglearray);
							CreateNodeArrays(sourcevertexarray);
							CreateVAO();
						}

						// ----------------------------------------------------------------
						// Dumps node info to a string

						const std::string DumpNodeInfoToString()
						{
							std::string text = vml::strings::StringFormat::Text("Node : {0}\n", Id);
							text += vml::strings::StringFormat::Text("Vertices : {0}\n", Vertices);
							text += vml::strings::StringFormat::Text("Indices  : {0}\n", VAOIndices);
							text += vml::strings::StringFormat::Text("Surfaces : {0}\n", SurfaceArray.size());
							text += vml::strings::StringFormat::Text("Bounding box minimum : {0} , {1} , {2}\n", BoundingBoxMin[0], BoundingBoxMin[1], BoundingBoxMin[2]);
							text += vml::strings::StringFormat::Text("Bounding box maximum : {0} , {1} , {2}\n", BoundingBoxMax[0], BoundingBoxMax[1], BoundingBoxMax[2]);
							text += vml::strings::StringFormat::Text("Bounding box extents : {0} , {1} , {2}\n", BoundingBoxHalfExtents[0]*2, BoundingBoxHalfExtents[1]*2, BoundingBoxHalfExtents[2]*2);
							return text;
						}

						// -------------------------------------------------------------
						// draw axis oriented node bounding box

						void DrawAOBBox(const glm::vec4 &col, vml::views::View *view, bool drawpoints = true)
						{
							vml::DebugRender.DrawAOBBox(view,
														OrientedBoundingBox[0], OrientedBoundingBox[1], OrientedBoundingBox[2], OrientedBoundingBox[3],
														OrientedBoundingBox[4], OrientedBoundingBox[5], OrientedBoundingBox[6], OrientedBoundingBox[7],
														col, drawpoints);
						}

						// -------------------------------------------------------------
						// draw axis oriented node bounding box

						void DrawAABBox(vml::views::View *view, bool drawpoints = true)
						{
							if (Visible == 1) vml::DebugRender.DrawAABBox(view,AlignedBoundingBox[0], AlignedBoundingBox[7], vml::colors::Green, drawpoints);
							if (Visible == 2) vml::DebugRender.DrawAABBox(view,AlignedBoundingBox[0], AlignedBoundingBox[7], vml::colors::Red, drawpoints);
						}
						
						// -------------------------------------------------------------
						// draw axis oriented node bounding box

						void DrawAABBox(const glm::vec4 &col, vml::views::View *view, bool drawpoints = true)
						{
							if (Visible == 1) vml::DebugRender.DrawAABBox(view,AlignedBoundingBox[0], AlignedBoundingBox[7], col, drawpoints);
							if (Visible == 2) vml::DebugRender.DrawAABBox(view,AlignedBoundingBox[0], AlignedBoundingBox[7], col, drawpoints);
						}
						
						// ----------------------------------------------------------------
						// ctor / dtor
						
						OctTreeNode(OctTreeNode *parent, const size_t id, const glm::vec3 &bmin, const glm::vec3 &bmax)
						{
							Parent					= parent;
							BoundingBoxMin			= bmin;
							BoundingBoxMax			= bmax;
							BoundingBoxCenter		= (BoundingBoxMin + BoundingBoxMax)*0.5f;
							BoundingBoxHalfExtents	= (BoundingBoxMax - BoundingBoxMin)*0.5f;
							AlignedBoundingBox[0]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[1]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[2]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[3]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[4]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[5]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[6]   = glm::vec3(0, 0, 0);
							AlignedBoundingBox[7]   = glm::vec3(0, 0, 0);
							OrientedBoundingBox[0]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[1]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[2]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[3]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[4]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[5]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[6]  = glm::vec3(0, 0, 0);
							OrientedBoundingBox[7]  = glm::vec3(0, 0, 0);
							Width					= sqrtf((BoundingBoxMax.x - BoundingBoxMin.x)*(BoundingBoxMax.x - BoundingBoxMin.x));
							Height				    = sqrtf((BoundingBoxMax.y - BoundingBoxMin.y)*(BoundingBoxMax.y - BoundingBoxMin.y));
							Depth				    = sqrtf((BoundingBoxMax.z - BoundingBoxMin.z)*(BoundingBoxMax.z - BoundingBoxMin.z));
							Visible					= false;
							Leaf					= false;
							Child[0]				= nullptr;
							Child[1]				= nullptr;
							Child[2]				= nullptr;
							Child[3]				= nullptr;
							Child[4]				= nullptr;
							Child[5]				= nullptr;
							Child[6]				= nullptr;
							Child[7]				= nullptr;
							VAOid					= 0;
							VertexBufferObject		= 0;
							IndexBufferObject		= 0;
							Vertices				= 0;
							Surfaces				= 0;
							VAOIndices				= 0;
							Id					    = id;
							Mptr					= nullptr;
							Vptr					= nullptr;
							P					    = nullptr;
							MV						= nullptr;
							MVP						= nullptr;
							N						= nullptr;
						}

						~OctTreeNode()
						{
							// delete vbo

							if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
							if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
							if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
						}

				};

				////////////////////////////////////////////////////////////////////////////
				//

				class OctTree
				{

					private:

						// ----------------------------------------------------------------
						// private data

						std::vector<OctTreeNode*>			 OctTreeNodes;					// octree nodes
						OctTreeNode							*Root;							// root node
						size_t								 MaxSurfaces;					// maximum number of surfaces per node
						unsigned int						 Flags;							// operation on mesh data flag
						size_t							     LeafNodes;						// renderable nodes count
						std::string							 ResourceFileName;				// resource file name
						std::string							 ResourceFileNameExt;			// resource file name extension
						std::vector<OctTreeSurface>			 LevelTriangleArray;			// Triangle arrays holding level mesh
						std::vector<vml::meshes::Vertex3d>   LevelVertexArray;				// Vertices holding mesh vertices
						glm::vec3							 LevelBoundingBoxMin;			// bounding box minimum
						glm::vec3							 LevelBoundingBoxMax;			// bounding box maximum
						glm::vec3							 LevelBoundingBoxExtents;		// bounding box dimensions
						size_t								 LevelSurfaces;					// Triangles for this mesh
						size_t								 LevelVertices;					// Vertices for this mesh
						float								 LevelRadius;					// radius
						OctTreeNode						   **Stack;
						OctTreeNode						   **RenderedNodes;
						size_t							     StackCounter;					// stack counter
						size_t							     RenderedNodesCount;			// Rendered nodes count
						glm::vec3						     Position;						// position vector
						glm::mat4						     M;								// model matrix
						glm::mat3						     N;								// normal matrix
						glm::mat4						     MV;							// model * view matrix
						glm::mat4						     MVP;							// model * view * projection matrix
						glm::mat4						     V;								// model matrix
						glm::mat4						     P;								// projection matrix
						vml::shaders::GlShaderProgram	    *DebugShader;
						vml::shaders::GlShaderProgram	    *PBRShader;
						float							     RenderedNodeRatio;
						int									 CurrentNode;

						GLint								LightPositionsLocation[32];
						GLint								LightColorsLocation[32];
						GLint								LightTypeLocation[32];
						GLint								LightCountLocation;

						// collision data

						OctreeCollisionSurface			  **CollisionSurfacesCacheArray;
						int									CollisionSurfacesCacheCount;
						vml::geo3d::collisions::MTV		   *MTVSArray;
						int									MTVSs;
						int									MTVSCount;

						// ---------------------------------------------------------------
						// scaling the octree

						void ScaleMesh(const glm::vec3 &scale)
						{
							for (size_t i = 0; i < LevelVertexArray.size(); i++)
							{
						
								LevelVertexArray[i].Pos[0] *= scale.x;
								LevelVertexArray[i].Pos[1] *= scale.y;
								LevelVertexArray[i].Pos[2] *= scale.z;
								LevelVertexArray[i].Pos[3] = 1;
							
							}

							ComputeMetrics();
						}

						// ---------------------------------------------------------------
						// Compute mesh metrics, bounding box, boung spheres and
						// center model at local origin

						void ComputeMetrics()
						{
							LevelBoundingBoxMin = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
							LevelBoundingBoxMax = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

							for (size_t i = 0; i < LevelVertices; i++)
							{
								if (LevelVertexArray[i].Pos[0] <= LevelBoundingBoxMin.x) LevelBoundingBoxMin.x = LevelVertexArray[i].Pos[0];
								if (LevelVertexArray[i].Pos[1] <= LevelBoundingBoxMin.y) LevelBoundingBoxMin.y = LevelVertexArray[i].Pos[1];
								if (LevelVertexArray[i].Pos[2] <= LevelBoundingBoxMin.z) LevelBoundingBoxMin.z = LevelVertexArray[i].Pos[2];
								if (LevelVertexArray[i].Pos[0] >= LevelBoundingBoxMax.x) LevelBoundingBoxMax.x = LevelVertexArray[i].Pos[0];
								if (LevelVertexArray[i].Pos[1] >= LevelBoundingBoxMax.y) LevelBoundingBoxMax.y = LevelVertexArray[i].Pos[1];
								if (LevelVertexArray[i].Pos[2] >= LevelBoundingBoxMax.z) LevelBoundingBoxMax.z = LevelVertexArray[i].Pos[2];
							}

							glm::vec3 Center = (LevelBoundingBoxMax + LevelBoundingBoxMin)*0.5f;

							// subtract center from every vertex this centres 
							// the mesh at (0,0,0) in mesh's coordinates

							for (size_t i = 0; i < LevelVertices; ++i)
							{
								LevelVertexArray[i].Pos[0] -= Center.x;
								LevelVertexArray[i].Pos[1] -= Center.y;
								LevelVertexArray[i].Pos[2] -= Center.z;
								LevelVertexArray[i].Pos[3] = 1;
							}

							LevelBoundingBoxMax -= Center;
							LevelBoundingBoxMin -= Center;
							LevelBoundingBoxExtents = LevelBoundingBoxMax - LevelBoundingBoxMin;

							// compute mesh bounding sphere

							LevelRadius = -FLT_MAX;

							for (size_t i = 0; i < LevelVertices; i++)
							{
								float d = LevelVertexArray[i].Pos[0] * LevelVertexArray[i].Pos[0] +
										  LevelVertexArray[i].Pos[1] * LevelVertexArray[i].Pos[1] +
										  LevelVertexArray[i].Pos[2] * LevelVertexArray[i].Pos[2];

								if (d >= LevelRadius) LevelRadius = d;
							}

							LevelRadius = sqrtf(LevelRadius);

						}

						// ---------------------------------------------------------------
						// add a surface to this mesh

						bool AddLevelSurface(const int i0, const int i1, const int i2, unsigned int collisionsurface)
						{
							// retrieve vertex indices

							if (i0 < 0 || i0 >= LevelVertices)
								vml::os::Error("Level builder : Out of range vertex indices I0 : %d for mesh : %s", i0, ResourceFileName.c_str());

							if (i1 < 0 || i1 >= LevelVertices)
								vml::os::Error("Level builder : Out of range vertex indices I1 : %d for mesh : %s", i1, ResourceFileName.c_str());

							if (i2 < 0 || i2 >= LevelVertices)
								vml::os::Error("Level builder : Out of range vertex indices I2 : %d for mesh : %s", i2, ResourceFileName.c_str());

							//	checks for equal indicies 

							if (i0 == i1 || i1 == i2 || i0 == i2)
							{
								vml::os::Warning("Level builder : Skipping coincident vertex indices I0 : %d , I1 : %d , I2 : %d , for mesh : %s", i0, i1, i2, ResourceFileName.c_str());
								return false;
							}

							// retrieve point coordinates and transform into glm vectors

							glm::vec3 V0 = glm::vec3(LevelVertexArray[i0].Pos[0], LevelVertexArray[i0].Pos[1], LevelVertexArray[i0].Pos[2]);
							glm::vec3 V1 = glm::vec3(LevelVertexArray[i1].Pos[0], LevelVertexArray[i1].Pos[1], LevelVertexArray[i1].Pos[2]);
							glm::vec3 V2 = glm::vec3(LevelVertexArray[i2].Pos[0], LevelVertexArray[i2].Pos[1], LevelVertexArray[i2].Pos[2]);

							// check equal for points 

							if ((vml::math::ranges::CloseEnough(V0.x, V1.x) &&
								 vml::math::ranges::CloseEnough(V0.y, V1.y) &&
								 vml::math::ranges::CloseEnough(V0.z, V1.z)))
							{
								vml::os::Warning("Level builder : Coincident vertex V0 : %f %f %f , V1 %f %f %f", V0.x, V0.y, V0.z, V1.x, V1.y, V1.z);
								return false;
							}

							if ((vml::math::ranges::CloseEnough(V1.x, V2.x) &&
								 vml::math::ranges::CloseEnough(V1.y, V2.y) &&
								 vml::math::ranges::CloseEnough(V1.z, V2.z)))
							{
								vml::os::Warning("Level builder : Coincident vertex V1 : %f %f %f , V2 %f %f %f", V1.x, V1.y, V1.z, V2.x, V2.y, V2.z);
								return false;
							}

							if ((vml::math::ranges::CloseEnough(V0.x, V2.x) &&
								 vml::math::ranges::CloseEnough(V0.y, V2.y) &&
								 vml::math::ranges::CloseEnough(V0.z, V2.z)))
							{
								vml::os::Warning("Level builder : Coincident vertex V0 : %f %f %f , V2 %f %f %f", V0.x, V0.y, V0.z, V2.x, V2.y, V2.z);
								return false;
							}

							// if we get here triangle is not degenerated
							// so we can create a new surface and insert into the
							// surface array 
							// retrieve adjacency indices

							LevelTriangleArray.emplace_back(OctTreeSurface(LevelSurfaces, i0, i1, i2, V0, V1, V2, collisionsurface));

							LevelSurfaces++;

							return true;
						}

						// ----------------------------------------------------------------
						//

						void ReleaseAll()
						{
							Log.Out("Octree", "Releasing level", ResourceFileName.c_str());

							// cancel main data buffers

							LevelVertexArray.clear();
							LevelTriangleArray.clear();

							// release nodes

							for (size_t i = 0; i < OctTreeNodes.size(); ++i)
								delete OctTreeNodes[i];

							// clear array

							OctTreeNodes.clear();

							// delete stack

							if (Stack)
							{
								delete[]Stack;
								Stack = nullptr;
							}

							if (RenderedNodes)
							{
								delete[]RenderedNodes;
								RenderedNodes = nullptr;
							}

							if (CollisionSurfacesCacheArray)
							{
								delete[]CollisionSurfacesCacheArray;
								CollisionSurfacesCacheArray=nullptr;
							}
					
							if (MTVSArray)
							{
								delete[]MTVSArray;
								MTVSArray = nullptr;
							}

							// clear debug navmesh

							NavMesh.ReleaseAll();

							// null data members

							Root                        = nullptr;
							StackCounter                = 0;
							LeafNodes                   = 0;
							LevelVertices               = 0;
							LevelSurfaces               = 0;
							Flags                       = 0;
							LevelRadius                 = 0;
							RenderedNodeRatio           = 0;
							RenderedNodesCount          = 0;
							LevelBoundingBoxMin         = glm::vec3(0, 0, 0);
							LevelBoundingBoxMax         = glm::vec3(0, 0, 0);
							LevelBoundingBoxExtents     = glm::vec3(0, 0, 0);
							ResourceFileName            = "";
							ResourceFileNameExt         = "";
							CollisionSurfacesCacheCount = 0;
							MTVSCount					= 0;
							CurrentNode					= 0;

							M   = glm::mat4(1);
							V   = glm::mat4(1);
							P   = glm::mat4(1);
							MV  = glm::mat4(1);
							MVP = glm::mat4(1);
							N   = glm::mat3(1);
							Position = glm::vec3(0, 0, 0);

						}

						// ----------------------------------------------------------------
						// allocate data for breadth-first traversal

						void CreateStack()
						{
							size_t n = OctTreeNodes.size();
							
							// allocate stack

							Stack = new OctTreeNode *[n];

							StackCounter = 0;

							for (size_t i = 0; i < n; ++i)
								Stack[i] = nullptr;

							// alloctae space for rednered nodes

							RenderedNodes = new OctTreeNode *[n];

							RenderedNodesCount = 0;

							for (size_t i = 0; i < n; ++i)
								RenderedNodes[i] = nullptr;

						}

						// ----------------------------------------------------------------
						//

						OctTreeNode *AddBox(OctTreeNode *parent, size_t i, const glm::vec3 &min, const glm::vec3 &max)
						{
							OctTreeNode *node = new OctTreeNode(parent, OctTreeNodes.size(), min, max);
							parent->SetChild(i, node);
							OctTreeNodes.emplace_back(node);
							return node;
						}

						// ----------------------------------------------------------------
						//
						
						std::vector<OctTreeNode*> SplitNode(OctTreeNode *node)
						{
							glm::vec3 bMin = node->GetBoundingBoxMin();
							float halfWidth = node->GetWidth()*0.5f;
							float halfHeight = node->GetHeight()*0.5f;
							float halfDepth = node->GetDepth()*0.5f;

							std::vector<OctTreeNode*> nodes;

							// far bottom left node

							nodes.emplace_back(AddBox(node, FAR_BOTTOM_LEFT_NODE, bMin, bMin + glm::vec3(halfWidth, halfHeight, halfDepth)));

							// far bottom right node

							nodes.emplace_back(AddBox(node, FAR_BOTTOM_RIGHT_NODE, bMin + glm::vec3(halfWidth, 0, 0), bMin + glm::vec3(2 * halfWidth, halfHeight, halfDepth)));

							// far top right node

							nodes.emplace_back(AddBox(node, FAR_TOP_RIGHT_NODE, bMin + glm::vec3(halfWidth, halfHeight, 0), bMin + glm::vec3(2 * halfWidth, 2 * halfHeight, halfDepth)));

							// far top left node

							nodes.emplace_back(AddBox(node, FAR_TOP_LEFT_NODE, bMin + glm::vec3(0, halfHeight, 0), bMin + glm::vec3(halfWidth, 2 * halfHeight, halfDepth)));

							// near bottom left node

							nodes.emplace_back(AddBox(node, NEAR_BOTTOM_LEFT_NODE, bMin + glm::vec3(0, 0, halfDepth), bMin + glm::vec3(halfWidth, halfHeight, 2 * halfDepth)));

							// near bottom right node

							nodes.emplace_back(AddBox(node, NEAR_BOTTOM_RIGHT_NODE, bMin + glm::vec3(halfWidth, 0, halfDepth), bMin + glm::vec3(2 * halfWidth, halfHeight, 2 * halfDepth)));

							// near top right node

							nodes.emplace_back(AddBox(node, NEAR_TOP_RIGHT_NODE, bMin + glm::vec3(halfWidth, halfHeight, halfDepth), bMin + glm::vec3(2 * halfWidth, 2 * halfHeight, 2 * halfDepth)));

							// near top left node

							nodes.emplace_back(AddBox(node, NEAR_TOP_LEFT_NODE, bMin + glm::vec3(0, halfHeight, halfDepth), bMin + glm::vec3(halfWidth, 2 * halfHeight, 2 * halfDepth)));

							return nodes;
						}

						// ----------------------------------------------------------------
						// intersect mesh' triangles with each cell

						std::vector<OctTreeSurface> CheckTrianglesInNode(OctTreeNode *node, std::vector<OctTreeSurface> &sourcelist)
						{
							std::vector<OctTreeSurface> destlist;

							glm::vec3 center      = node->GetBoundingBoxCenter();
							glm::vec3 halfextents = node->GetBoundingBoxHalfExtents();
							glm::vec3 bmin        = node->GetBoundingBoxMin();
							glm::vec3 bmax        = node->GetBoundingBoxMax();
 
							// enlarging node bounding box by an epsilon to prevent
							// faces being considered out when they are lying on 
							// the bounding box planes

							glm::vec3 u = bmin - center;
							glm::vec3 v = bmax - center;

							float thickness = 0.1f;

							u = glm::normalize(u);
							v = glm::normalize(v);

							bmin += u * thickness;
							bmax += v * thickness;

							// check if triangles inside boundng box

							for (size_t p = 0; p < sourcelist.size(); ++p)
							{

								int i = sourcelist[p].GetI1();
								int j = sourcelist[p].GetI2();
								int k = sourcelist[p].GetI3();

								const glm::vec3 n = sourcelist[p].GetNormal();

								glm::vec3 p0(LevelVertexArray[i].Pos[0], LevelVertexArray[i].Pos[1], LevelVertexArray[i].Pos[2]);
								glm::vec3 p1(LevelVertexArray[j].Pos[0], LevelVertexArray[j].Pos[1], LevelVertexArray[j].Pos[2]);
								glm::vec3 p2(LevelVertexArray[k].Pos[0], LevelVertexArray[k].Pos[1], LevelVertexArray[k].Pos[2]);

								// build a bounding box for this triangle
								// if triangle is entirely inside the bounding box
								// add it to the surface list, else 
								// clip it against bounding box

								glm::vec3 tribmin = p0;

								if (p1.x <= tribmin.x) tribmin.x = p1.x;
								if (p2.x <= tribmin.x) tribmin.x = p2.x;
								if (p1.y <= tribmin.y) tribmin.y = p1.y;
								if (p2.y <= tribmin.y) tribmin.y = p2.y;
								if (p1.z <= tribmin.z) tribmin.z = p1.z;
								if (p2.z <= tribmin.z) tribmin.z = p2.z;

								glm::vec3 tribmax = p0;

								if (p1.x >= tribmax.x) tribmax.x = p1.x;
								if (p2.x >= tribmax.x) tribmax.x = p2.x;
								if (p1.y >= tribmax.y) tribmax.y = p1.y;
								if (p2.y >= tribmax.y) tribmax.y = p2.y;
								if (p1.z >= tribmax.z) tribmax.z = p1.z;
								if (p2.z >= tribmax.z) tribmax.z = p2.z;

								int aabboxtest = vml::geo3d::intersections::AABBoxVsAABBox(tribmin, tribmax, bmin, bmax);
															   								 
								if (aabboxtest != vml::geo3d::intersections::AABBOX_DISJOINT)
								{
									sourcelist[p].IntersectionFlag = aabboxtest;

									destlist.emplace_back(sourcelist[p]);
								}

							}

							return destlist;
						}

						// ----------------------------------------------------------------
						// recursicve function to split a node into further 8 children and
						// add triangles if they intersects any of the previously split children

						void RecurseNode(OctTreeNode *node, std::vector<OctTreeSurface> &sourcelist)
						{

							std::vector<OctTreeSurface> destlist = CheckTrianglesInNode(node, sourcelist);

							if (destlist.size() > MaxSurfaces)
							{

								std::vector<OctTreeNode*> nodes = SplitNode(node);

								//	vml::CMessage::Trace(L"Branch node, Surfaces in node %d , recursing\n", destlist.size());

								RecurseNode(nodes[0], destlist);
								RecurseNode(nodes[1], destlist);
								RecurseNode(nodes[2], destlist);
								RecurseNode(nodes[3], destlist);
								RecurseNode(nodes[4], destlist);
								RecurseNode(nodes[5], destlist);
								RecurseNode(nodes[6], destlist);
								RecurseNode(nodes[7], destlist);

							}
							else
							{
							
								if (destlist.size() > 0)
								{
								//	vml::CMessage::Trace(L"Leaf node, Surfaces in node %d\n", destlist.size());

									node->CreateNode(LevelVertexArray, destlist);
							
									LeafNodes++;
								}
	
							}
						}

						// ----------------------------------------------------------------
						// create collision surfaces cache

						void CreateCollisionSurfacesCache()
						{
							CollisionSurfacesCacheCount = 0;

							for (size_t i = 0; i < LevelTriangleArray.size(); ++i)
							{
								if (LevelTriangleArray[i].GetCollisionFlag())
								{
									CollisionSurfacesCacheCount++;
								}
							}

							// allocate collision surface cache
							
							if (CollisionSurfacesCacheCount == 0)
								vml::os::Error("Cannot allocate null collision surfaces cache array");

							CollisionSurfacesCacheArray = new OctreeCollisionSurface*[CollisionSurfacesCacheCount];
						
							// allocate MTVS
							
							if (MTVSs == 0)
								vml::os::Error("Cannot allocate null mtvs array");

							MTVSArray = new vml::geo3d::collisions::MTV[MTVSs];
							MTVSCount = 0;
						
						}

						///////////////////////////////////////////

						int TriangleEllipsoidCollision(const glm::vec3 &pos,
													   const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2,
													   const glm::vec3 &surfacenormal,
													   float M00,float M01,float M02,
													   float M10,float M11,float M12,
													   float M20,float M21,float M22,
													   float Invmm00,float Invmm01,float Invmm02,
													   float Invmm10,float Invmm11,float Invmm12,
													   float Invmm20,float Invmm21,float Invmm22,
													   vml::geo3d::collisions::MTV &mtv,
													   const float eps = vml::math::EPSILON)
						{

							// extract rotation matrix
							// we need only the rotational part
							// thus the matrix is multiplied by the inverse
							// scaling factors, also the matrix is 
							// scaled by the ellipsoid half sizes
							/*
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
							*/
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

							if (dist < 1 + eps)
							{

								if (dist > -eps && dist < eps)
									return 0;

								dist = 1.0f / sqrtf(dist);

								glm::vec3 dir((contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20)*(1 - dist),
											  (contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21)*(1 - dist),
											  (contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22)*(1 - dist));

								float magnitude = dir.x*dir.x + dir.y*dir.y + dir.z*dir.z;

								if (magnitude > -vml::math::EPSILON && magnitude < vml::math::EPSILON)
									return 0;

								// unmap contact point

								glm::vec3 unmappedcontactpoint(contactpoint.x*M00 + contactpoint.y*M10 + contactpoint.z*M20 + pos.x,
															   contactpoint.x*M01 + contactpoint.y*M11 + contactpoint.z*M21 + pos.y,
															   contactpoint.x*M02 + contactpoint.y*M12 + contactpoint.z*M22 + pos.z);

								magnitude = sqrtf(magnitude);

								dir.x /= magnitude;
								dir.y /= magnitude;
								dir.z /= magnitude;

								mtv.Distance = magnitude * 1.01f;
								mtv.Normal = dir;								// pointing out of sphere center
								mtv.SurfaceNormal = surfacenormal;
								mtv.ContactPoint = unmappedcontactpoint;
								mtv.HasContactPoints = true;

								return 1;
							}

							return 0;
						}

					public:

						// ---------------------------------------------------------------
						// mesh modifiers flags ( internal, written in flags member data )

						static const unsigned int FINALIZED				 = vml::bits32::BIT1;
						static const unsigned int COMPILED				 = vml::bits32::BIT2;

						// ---------------------------------------------------------------
						// mesh modifiers flags ( written in flags member data )

						static const unsigned int PER_FACE_NORMALS       = vml::bits32::BIT7;
						static const unsigned int SHARED_NORMALS         = vml::bits32::BIT8;
						static const unsigned int FIT_TO_UNIT_BOX        = vml::bits32::BIT16;
						static const unsigned int VERTICES_TRANSFORMED   = vml::bits32::BIT17;
						static const unsigned int METRICS_COMPUTED       = vml::bits32::BIT18;

						// ----------------------------------------------------------------
						//

						static const unsigned int FAR_BOTTOM_LEFT_NODE   = 0;
						static const unsigned int FAR_BOTTOM_RIGHT_NODE  = 1;
						static const unsigned int FAR_TOP_RIGHT_NODE     = 2;
						static const unsigned int FAR_TOP_LEFT_NODE      = 3;
						static const unsigned int NEAR_BOTTOM_LEFT_NODE  = 4;
						static const unsigned int NEAR_BOTTOM_RIGHT_NODE = 5;
						static const unsigned int NEAR_TOP_RIGHT_NODE    = 6;
						static const unsigned int NEAR_TOP_LEFT_NODE     = 7;

						// ----------------------------------------------------------------

						vml::octree::NavMesh		  NavMesh;
						vml::lighttype::GlPBRMaterial PBRMaterial;
						glm::vec3					  LightPositionsTransformed[32];
						glm::vec3					  LightPositions[32];
						glm::vec3					  LightColors[32];
						float						  LightPower[32];
						int							  LightType[32];
						unsigned int				  pbrLights;

						// ----------------------------------------------------------------
						// getters

						unsigned int GetFlags()							const { return Flags; }
						bool AreNormalsComputed()						const { return vml::bits32::Get(Flags, PER_FACE_NORMALS); }
						bool AreSharedNormalsComputed()					const { return vml::bits32::Get(Flags, SHARED_NORMALS); }
						bool IsBoxNormalized()							const { return vml::bits32::Get(Flags, FIT_TO_UNIT_BOX); }
						bool IsFinalized()								const { return vml::bits32::Get(Flags, FINALIZED); }
						size_t GetLevelSurfaceCount()					const { return LevelSurfaces; }
						size_t GetLevelVertexCount()					const { return LevelVertices; }
						float GetLevelRadius()							const { return LevelRadius; }
						float GetLevelWidth()							const { return LevelBoundingBoxExtents[0]; }
						float GetLevelHeight()							const { return LevelBoundingBoxExtents[1]; }
						float GetLevelDepth()							const { return LevelBoundingBoxExtents[2]; }
						const glm::vec3 &GetLevelBoundingBoxMin()		const { return LevelBoundingBoxMin; }
						const glm::vec3 &GetLevelBoundingBoxMax()		const { return LevelBoundingBoxMax; }
						const glm::vec3 &GetLevelBoundingBoxExtents()	const { return LevelBoundingBoxExtents; }
						OctTreeNode *GetNodeAt(int pos)					const { return OctTreeNodes[pos]; }
						OctTreeNode *GetRoot()							const { return Root; }
						size_t GetMaxSurfaces()							const { return MaxSurfaces; }
						size_t GetNodesCount()							const { return OctTreeNodes.size(); }
						const glm::vec3 &GetPosition()					const { return Position; }
						size_t GetLeafNodesCount()						const { return LeafNodes; }
						int GetRenderedNodesCount()						const { return RenderedNodesCount; }
						float GetRenderedNodeRatio()					const { return RenderedNodeRatio; }
						int GetCurrentNode()							const { return CurrentNode; }

						void SetCurrentNode(int i)
						{
							CurrentNode = i;
							size_t n = OctTreeNodes.size()-1;
							if (CurrentNode >= n) CurrentNode = n;
						}

						void GetNextCurrentNode()
						{
							size_t n = OctTreeNodes.size() - 1;
							CurrentNode++;
							if (CurrentNode >= n) CurrentNode = n;
						}

						void GetPrevCurrentNode()
						{
							CurrentNode--;
							if (CurrentNode <= 0) CurrentNode = 0;
						}

						// ----------------------------------------------------------------
						// transform octrees nodes accoridng to root orientation 

						void Transform(vml::views::View *view)
						{
							if (!vml::bits32::Get(Flags, COMPILED))
								vml::os::Error("Octree Transform : Compile Map first");

							// get parent matrix pointer

							float *MPtr = glm::value_ptr(M);

							// compute model matrix

							MPtr[ 0] = 1;
							MPtr[ 1] = 0;
							MPtr[ 2] = 0;
							MPtr[ 3] = 0;
							MPtr[ 4] = 0;
							MPtr[ 5] = 1;
							MPtr[ 6] = 0;
							MPtr[ 7] = 0;
							MPtr[ 8] = 0;
							MPtr[ 9] = 0;
							MPtr[10] = 1;
							MPtr[11] = 0;
							MPtr[12] = Position.x;
							MPtr[13] = Position.y;
							MPtr[14] = Position.z;
							MPtr[15] = 1;
							
							// compute mv matrix

							V   = view->GetView();
							P   = view->GetProjection();
							MV  = V * M;
							MVP = P * MV;

							// get model * view matrix

							const float *MVptr = glm::value_ptr(MV);

							// normal matrix is computed as the inverse transpose
							// of the model view matrix, this causes the 
							// first 3x3 order for this matrix is meant to be divided 
							// by each scaling factor along correspondig axes, so 
							// we need to unskew normal matrix

							float Determinant= (+ MVptr[0] * (MVptr[5] * MVptr[10] - MVptr[6] * MVptr[9])
											    - MVptr[1] * (MVptr[4] * MVptr[10] - MVptr[6] * MVptr[8])
						  					    + MVptr[2] * (MVptr[4] * MVptr[ 9] - MVptr[5] * MVptr[8]));
					
							if (Determinant > -vml::math::EPSILON && Determinant < vml::math::EPSILON) Determinant = 1.0f/vml::math::EPSILON;
								else Determinant = 1.0f / Determinant;
							
						//	float scx = Scaling.x * Determinant;
						//	float scy = Scaling.y * Determinant;
						//	float scz = Scaling.z * Determinant;

							float scx = Determinant;
							float scy = Determinant;
							float scz = Determinant;

							float *Nptr = glm::value_ptr(N);

							Nptr[0] = +(MVptr[5] * MVptr[10] - MVptr[9] * MVptr[6]) * scx;
							Nptr[1] = -(MVptr[4] * MVptr[10] - MVptr[8] * MVptr[6]) * scx;
							Nptr[2] = +(MVptr[4] * MVptr[ 9] - MVptr[8] * MVptr[5]) * scx;
							Nptr[3] = -(MVptr[1] * MVptr[10] - MVptr[9] * MVptr[2]) * scy;
							Nptr[4] = +(MVptr[0] * MVptr[10] - MVptr[8] * MVptr[2]) * scy;
							Nptr[5] = -(MVptr[0] * MVptr[ 9] - MVptr[8] * MVptr[1]) * scy;
							Nptr[6] = +(MVptr[1] * MVptr[ 6] - MVptr[5] * MVptr[2]) * scz;
							Nptr[7] = -(MVptr[0] * MVptr[ 6] - MVptr[4] * MVptr[2]) * scz;
							Nptr[8] = +(MVptr[0] * MVptr[ 5] - MVptr[4] * MVptr[1]) * scz;

							// transform octree bounding boxes

							for (size_t i = 0; i < OctTreeNodes.size(); ++i)
							{

								OctTreeNodes[i]->TransformBoundingBoxes( glm::value_ptr(M),
									                                     glm::value_ptr(V),
									                                     glm::value_ptr(P), 
									                                     glm::value_ptr(N), 
									                                     glm::value_ptr(MV), 
									                                     glm::value_ptr(MVP) );
							
							}

							// breadth first octree traversal

							Stack[0] = Root;

							StackCounter = 1;

							RenderedNodesCount = 0;

							for (size_t i = 0; i < StackCounter; ++i)
							{
								if (Stack[i]->TestAABBox(view->GetFrustumPlanes()))
								{
									if (Stack[i]->IsLeaf())
									{
										RenderedNodes[RenderedNodesCount++] = Stack[i];
									}
									else
									{
										if ( Stack[i]->GetChild(0) ) Stack[StackCounter++] = Stack[i]->GetChild(0);
										if ( Stack[i]->GetChild(1) ) Stack[StackCounter++] = Stack[i]->GetChild(1);
										if ( Stack[i]->GetChild(2) ) Stack[StackCounter++] = Stack[i]->GetChild(2);
										if ( Stack[i]->GetChild(3) ) Stack[StackCounter++] = Stack[i]->GetChild(3);
										if ( Stack[i]->GetChild(4) ) Stack[StackCounter++] = Stack[i]->GetChild(4);
										if ( Stack[i]->GetChild(5) ) Stack[StackCounter++] = Stack[i]->GetChild(5);
										if ( Stack[i]->GetChild(6) ) Stack[StackCounter++] = Stack[i]->GetChild(6);
										if ( Stack[i]->GetChild(7) ) Stack[StackCounter++] = Stack[i]->GetChild(7);
									}
								}
							}

							// compute rednered node ratio

							RenderedNodeRatio = 100.0f*float( RenderedNodesCount ) / float(LeafNodes);

						}
					
						// ----------------------------------------------------------------
						// find node(s) the players is in

						bool ResolvePlayerCollisions2(vml::views::View *view,
													  vml::objects::Object3d *object,
													  vml::geo3d::collisions::MTV &mtv)
						{
							// traverse the octree and finds the node(s) the player is in

							const glm::vec3 *boundingbox = object->GetAlignedBoundingBox();

							Stack[0] = Root;

							StackCounter = 1;

							CollisionSurfacesCacheCount = 0;

							for (size_t i = 0; i < StackCounter; ++i)
							{

								if (vml::geo3d::intersections::AABBoxVsAABBox(boundingbox[0], boundingbox[7], Stack[i]->GetBoundingBoxMin(), Stack[i]->GetBoundingBoxMax()))
								{

									if (Stack[i]->IsLeaf())
									{

									//	vml::DebugRender.DrawAABBox(Stack[i]->GetBoundingBoxMin(), Stack[i]->GetBoundingBoxMax(), vml::colors::Wheat, view);
					
										glm::vec3 bmin = Stack[i]->ColGrid.MapPointToCell(boundingbox[0]);
										glm::vec3 bmax = Stack[i]->ColGrid.MapPointToCell(boundingbox[7]);
										
										int cellsize = Stack[i]->ColGrid.GetGridSize() - 1;

										int x1 = (int)bmin.x;
										int y1 = (int)bmin.y;
										int z1 = (int)bmin.z;
										int x2 = (int)bmax.x;
										int y2 = (int)bmax.y;
										int z2 = (int)bmax.z;

										if (x1 <= 0) x1 = 0;
										if (y1 <= 0) y1 = 0;
										if (z1 <= 0) z1 = 0;
										if (x2 <= 0) x2 = 0;
										if (y2 <= 0) y2 = 0;
										if (z2 <= 0) z2 = 0;

										if (x1 >= cellsize) x1 = cellsize;
										if (y1 >= cellsize) y1 = cellsize;
										if (z1 >= cellsize) z1 = cellsize;
										if (x2 >= cellsize) x2 = cellsize;
										if (y2 >= cellsize) y2 = cellsize;
										if (z2 >= cellsize) z2 = cellsize;

										int gridsize = Stack[i]->ColGrid.GetGridSize();
										int gridsizeX2 = gridsize * gridsize;

										// clean visited cells

										for (size_t z = z1; z <= z2; ++z)
										{
											for (size_t y = y1; y <= y2; ++y)
											{
												for (size_t x = x1; x <= x2; ++x)
												{
													int address = x + y * gridsize + z * gridsizeX2;

													CollisionGridCell *cell =Stack[i]->ColGrid.GetCell(address);

													for (size_t t = 0; t < cell->CollisionSurfaces.size(); ++t)
													{

														cell->CollisionSurfaces[t]->Visited = 0;

														CollisionSurfacesCacheArray[CollisionSurfacesCacheCount++] = cell->CollisionSurfaces[t];

													}

								//					cell->DrawAABBox(vml::colors::White, view);

												}
											}
										}
										
									}
									else
									{
										if (Stack[i]->GetChild(0)) Stack[StackCounter++] = Stack[i]->GetChild(0);
										if (Stack[i]->GetChild(1)) Stack[StackCounter++] = Stack[i]->GetChild(1);
										if (Stack[i]->GetChild(2)) Stack[StackCounter++] = Stack[i]->GetChild(2);
										if (Stack[i]->GetChild(3)) Stack[StackCounter++] = Stack[i]->GetChild(3);
										if (Stack[i]->GetChild(4)) Stack[StackCounter++] = Stack[i]->GetChild(4);
										if (Stack[i]->GetChild(5)) Stack[StackCounter++] = Stack[i]->GetChild(5);
										if (Stack[i]->GetChild(6)) Stack[StackCounter++] = Stack[i]->GetChild(6);
										if (Stack[i]->GetChild(7)) Stack[StackCounter++] = Stack[i]->GetChild(7);
									}

								}

							}
									
							// vml::DebugRender.DrawAABBox(boundingbox[0], boundingbox[7], vml::colors::Green, view);

							// clear mtv

							MTVSCount = 0;

							vml::geo3d::collisions::EllipsoidCollider *collider = nullptr;

							for (size_t j = 0; j < object->GetEllipsoidCollidersCount(); ++j)
							{

								collider = object->GetEllipsoidCollider(j);

								// vml::DebugRender.DrawColliderEllipsoid(collider, view);

								// axis oriented used to compute collision detection
								// ellipsoid has the same axis whose object is 
								// attached to 

								const glm::vec3 &pos   = collider->GetPosition();
								const glm::vec3 &right = collider->GetRightVector();
								const glm::vec3 &up    = collider->GetUpVector();
								const glm::vec3 &fwd   = collider->GetForwardVector();
								const glm::vec3 &radii = collider->GetRadii();

								// extract rotation matrix
								// we need only the rotational part
								// thus the matrix is multiplied by the inverse
								// scaling factors, also the matrix is
								// scaled by the ellipsoid half sizes

								float halfxradius = 0.5f * radii.x;
								float halfyradius = 0.5f * radii.y;
								float halfzradius = 0.5f * radii.z;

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
								
								for (size_t i = 0; i < CollisionSurfacesCacheCount; ++i)
								{
									// test surface if its nto visited

									if (!CollisionSurfacesCacheArray[i]->Visited)
									{

										// clean mtv

										mtv.Distance	     = 0.0f;
										mtv.Normal			 = glm::vec3(0, 0, 0);
										mtv.ContactPoint	 = glm::vec3(0, 0, 0);
										mtv.SurfaceNormal	 = glm::vec3(0, 0, 0);
										mtv.HasContactPoints = false;
										
										// ellipsoid triangle collision

										if (TriangleEllipsoidCollision( pos,
																		CollisionSurfacesCacheArray[i]->P0,
																		CollisionSurfacesCacheArray[i]->P1,
																		CollisionSurfacesCacheArray[i]->P2,
																		CollisionSurfacesCacheArray[i]->N,
																		M00,M01,M02,
																		M10,M11,M12,
																		M20,M21,M22,
																		Invmm00,Invmm01,Invmm02,
																		Invmm10,Invmm11,Invmm12,
																		Invmm20,Invmm21,Invmm22,
																		mtv ))
										{
										//	if (MTVSCount > 128)
										//		vml::os::Error("Exceeded mtvs count");

											/*
											
											vml::DebugRender.DrawColliderEllipsoid(collider, view);
											
											vml::DebugRender.DrawTriangle(CollisionSurfacesCacheArray[i]->P0,
																		  CollisionSurfacesCacheArray[i]->P1,
																		  CollisionSurfacesCacheArray[i]->P2,
																		  vml::colors::Yellow,
																		  view);
											
											*/

											CollisionSurfacesCacheArray[i]->Visited = 1;

											MTVSArray[MTVSCount] = mtv;
											MTVSArray[MTVSCount].P0 = CollisionSurfacesCacheArray[i]->P0;
											MTVSArray[MTVSCount].P1 = CollisionSurfacesCacheArray[i]->P1;
											MTVSArray[MTVSCount].P2 = CollisionSurfacesCacheArray[i]->P2;
											MTVSArray[MTVSCount].Collider = collider;
											MTVSCount++;

										}
									}
								}
							}

							// clear the surfaces flag

							for (size_t i = 0; i < CollisionSurfacesCacheCount; ++i)
								CollisionSurfacesCacheArray[i]->Visited = 0;

							// choose minimum mtv

							if (MTVSCount > 0)
							{

								float mindist = MTVSArray[0].Distance;
								int minid = 0;

								for (size_t i = 1; i < MTVSCount; ++i)
									if (MTVSArray[i].Distance < mindist) { mindist = MTVSArray[i].Distance; minid = i; }

								mtv.Distance         = MTVSArray[minid].Distance*1.5f;
								mtv.P0				 = MTVSArray[minid].P0;
								mtv.P1				 = MTVSArray[minid].P1;
								mtv.P2				 = MTVSArray[minid].P2;
								mtv.Normal           = MTVSArray[minid].Normal;
								mtv.SurfaceNormal    = MTVSArray[minid].SurfaceNormal;
								mtv.ContactPoint     = MTVSArray[minid].ContactPoint;
								mtv.Collider	     = MTVSArray[minid].Collider;
								mtv.HasContactPoints = true;
							
								return 1;
							}

							return 0;
						}

						// ----------------------------------------------------------------
						// find node(s) the ray intercepts

						bool FindNodesInterceptedByRay(const glm::vec3 &a,const glm::vec3 &b,glm::vec3 &impactpoint,glm::vec3 &impactnormal,vml::views::View *view)
						{

							glm::vec3 p, q;
							float tmin, tmax;
							OctreeCollisionSurface *collisiontriangle=nullptr;

							float dx = b.x - a.x;
							float dy = b.y - a.y;
							float dz = b.z - a.z;
							float d = dx * dx + dy * dy + dz * dz;
							if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
								return false;

							Stack[0] = Root;

							StackCounter = 1;

							CollisionSurfacesCacheCount = 0;

							for (size_t i = 0; i < StackCounter; ++i)
							{
		
								if (vml::geo3d::intersections::AABBoxVsLine(Stack[i]->GetBoundingBoxMin(), Stack[i]->GetBoundingBoxMax(),
																			a, b,
																			p, q,
																			tmin, tmax) != vml::geo3d::intersections::AABBOX_RAY_OUTSIDE)
								{
					
									//	vml::DebugRender.DrawPoint(p, vml::colors::Green, view);
									//	vml::DebugRender.DrawPoint(q, vml::colors::Yellow, view);

									if (Stack[i]->IsLeaf())
									{

									//	vml::DebugRender.DrawAABBox(Stack[i]->GetBoundingBoxMin(), Stack[i]->GetBoundingBoxMax(), vml::colors::White, view);

										for (size_t j = 0; j < Stack[i]->ColGrid.GetCellSCount(); ++j)
										{

											CollisionGridCell *cell = Stack[i]->ColGrid.GetCell(j);

											if (vml::geo3d::intersections::AABBoxVsLine(cell->GetBoundingBoxMin(), cell->GetBoundingBoxMax(),
																						a, b,
																						p, q,
																						tmin, tmax) != vml::geo3d::intersections::AABBOX_RAY_OUTSIDE)
											{

									//			cell->DrawAABBox(vml::colors::Wheat, view);

												for (size_t k = 0; k < cell->CollisionSurfaces.size(); ++k)
												{
													OctreeCollisionSurface *s = cell->CollisionSurfaces[k];

													s->Visited = 0;

													CollisionSurfacesCacheArray[CollisionSurfacesCacheCount++] = s;

												}

											}

										}

									}
									else
									{
										if (Stack[i]->GetChild(0)) Stack[StackCounter++] = Stack[i]->GetChild(0);
										if (Stack[i]->GetChild(1)) Stack[StackCounter++] = Stack[i]->GetChild(1);
										if (Stack[i]->GetChild(2)) Stack[StackCounter++] = Stack[i]->GetChild(2);
										if (Stack[i]->GetChild(3)) Stack[StackCounter++] = Stack[i]->GetChild(3);
										if (Stack[i]->GetChild(4)) Stack[StackCounter++] = Stack[i]->GetChild(4);
										if (Stack[i]->GetChild(5)) Stack[StackCounter++] = Stack[i]->GetChild(5);
										if (Stack[i]->GetChild(6)) Stack[StackCounter++] = Stack[i]->GetChild(6);
										if (Stack[i]->GetChild(7)) Stack[StackCounter++] = Stack[i]->GetChild(7);
									}
								}
							}

							// find nearest triangle

							tmax              = FLT_MAX;
							q                 = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
							collisiontriangle = nullptr;

							for (size_t i = 0; i < CollisionSurfacesCacheCount; ++i)
							{
								OctreeCollisionSurface *s = CollisionSurfacesCacheArray[i];

								if (!s->Visited)
								{
									s->Visited = 1;
																										
									if (vml::geo3d::intersections::LineTriangleIntr(s->P0, s->P1, s->P2, a, b, p,tmin))
									{
								
									//	glm::vec3 p0 = s->P0;
									//	glm::vec3 p1 = s->P1;
									//	glm::vec3 p2 = s->P2;

									//	vml::DebugRender.DrawTriangle(p0, p1, p2, vml::colors::Grey, view);
									//	vml::DebugRender.DrawPoint(p, vml::colors::Green, view);

										if (tmin < tmax)
										{
											tmax = tmin;
											q = p;
											collisiontriangle = s;
										}
									}

								}
							}
							
							for (size_t i = 0; i < CollisionSurfacesCacheCount; ++i)
								CollisionSurfacesCacheArray[i]->Visited = 0;
							
							if (collisiontriangle)
							{
								impactpoint = q;
								impactnormal = collisiontriangle->N;
								return true;
							}

							/*
							vml::DebugRender.DrawLine(a, b, vml::colors::Green, vml::colors::Green, view, false);

							if (collisiontriangle)
							{
								glm::vec3 p0 = collisiontriangle->P0;
								glm::vec3 p1 = collisiontriangle->P1;
								glm::vec3 p2 = collisiontriangle->P2;

								vml::DebugRender.DrawTriangle(p0, p1, p2, vml::colors::Grey, view);

								vml::DebugRender.DrawPoint(q, vml::colors::Green, view);

							}
							*/

							return false;
						}

						// ----------------------------------------------------------------
						//
						
						void DrawNavMesh(vml::views::View *view)
						{
							if (view == nullptr)
								vml::os::Error("OcTree DebugRender : Null matrix cam for mesh directional light rendering");

							vml::DebugRender.DrawAABBox(view,NavMesh.AlignedBoundingBox[0], NavMesh.AlignedBoundingBox[7], glm::vec4(0, 0, 1, 1), true);

							// draw axis oriented node bounding box
							
							glEnable(GL_CULL_FACE);
							glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

							GLuint shaderProgram = DebugShader->GetID();

							glUseProgram(shaderProgram);

							// set shader locations

							glUniformMatrix4fv(DebugShader->GetViewMatrixLocation(), 1, GL_FALSE, Root->GetVptr());
							glUniformMatrix4fv(DebugShader->GetProjectionMatrixLocation(), 1, GL_FALSE, Root->GetPptr());
							glUniformMatrix4fv(DebugShader->GetModelMatrixLocation(), 1, GL_FALSE, Root->GetMptr());
							glUniformMatrix3fv(DebugShader->GetNormalMatrixLocation(), 1, GL_FALSE, Root->GetNptr());
							glUniformMatrix4fv(DebugShader->GetModelViewMatrixLocation(), 1, GL_FALSE, Root->GetMVptr());
							glUniformMatrix4fv(DebugShader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, Root->GetMVPptr());

							GLuint SingleColorLocation = glGetUniformLocation(shaderProgram, "Color");

							float c = 1.0f;

							glm::vec4 color = glm::vec4(c, c, c, 1);

							glUniform4fv(SingleColorLocation, 1, &color[0]);

							// draw mesh

							glBindVertexArray(NavMesh.GetVAOid());

							glDrawElements(
											GL_TRIANGLES,				// mode
											NavMesh.GetVAOIndices(),	// count
											GL_UNSIGNED_INT,			// type
											(void*)0					// element array buffer offset
											);

							glBindVertexArray(0);
							glUseProgram(0);

						}

						// ----------------------------------------------------------------
						//
						
						void DrawNode0(vml::views::View *view,int pi,int pj,int pk)
						{
						
							if (view == nullptr)
								vml::os::Error("OctTree DebugRender : Null matrix cam for mesh directional light rendering");
							
							//if (OctTreeNodes[j]->IsVisible())
							{
								OctTreeNodes[CurrentNode]->DrawAABBox(view);
							}
							
							glm::vec3 lightcolor = LightColors[0] * LightPower[0];
							LightPositionsTransformed[0] = glm::vec3(view->GetView() * glm::vec4(LightPositions[0].x, LightPositions[0].y, LightPositions[0].z, 1));
							pbrLights = 1;

							GLuint shaderProgram = PBRShader->GetID();

							glUseProgram(shaderProgram);

							// set shader locations

							glUniformMatrix4fv(PBRShader->GetViewMatrixLocation(), 1, GL_FALSE, Root->GetVptr());
							glUniformMatrix4fv(PBRShader->GetProjectionMatrixLocation(), 1, GL_FALSE, Root->GetPptr());
							glUniformMatrix4fv(PBRShader->GetModelMatrixLocation(), 1, GL_FALSE, Root->GetMptr());
							glUniformMatrix3fv(PBRShader->GetNormalMatrixLocation(), 1, GL_FALSE, Root->GetNptr());
							glUniformMatrix4fv(PBRShader->GetModelViewMatrixLocation(), 1, GL_FALSE, Root->GetMVptr());
							glUniformMatrix4fv(PBRShader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, Root->GetMVPptr());

							// lights

							glUniform3f(LightPositionsLocation[0], LightPositionsTransformed[0].x, LightPositionsTransformed[0].y, LightPositionsTransformed[0].z);
							glUniform3f(LightColorsLocation[0], lightcolor.x, lightcolor.y, lightcolor.z);
							glUniform1ui(LightCountLocation, pbrLights);

							glUniform3f(PBRShader->GetAlbedoLocation(), PBRMaterial.Albedo.r, PBRMaterial.Albedo.g, PBRMaterial.Albedo.b);
							glUniform1f(PBRShader->GetAOLocation(), PBRMaterial.AO);
							glUniform1f(PBRShader->GetMetallicLocation(), PBRMaterial.Metallic);
							glUniform1f(PBRShader->GetRoughnessLocation(), PBRMaterial.Roughness);

							glEnable(GL_CULL_FACE);
							glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

							if ( OctTreeNodes[CurrentNode]->IsLeaf() )
							{

								// draw mesh

								glBindVertexArray(OctTreeNodes[CurrentNode]->GetVAOid());

								glDrawElements(
												GL_TRIANGLES,									// mode
												OctTreeNodes[CurrentNode]->GetVAOIndicesCount(),			// count
												GL_UNSIGNED_INT,								// type
												(void*)0										// element array buffer offset
											);

								glBindVertexArray(0);
								glBindBuffer(GL_ARRAY_BUFFER, 0);
								glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

							}

							glUseProgram(0);

							return ;

							if (OctTreeNodes[CurrentNode]->IsLeaf())
							{
								
								size_t n = OctTreeNodes[CurrentNode]->ColGrid.GetCellSCount();
	
								for (size_t i = 0; i < n; ++i)
								{
		//							OctTreeNodes[j]->ColGrid.GetCell(i)->DrawAABBox(vml::colors::Grey, view);
							
								}

								OctTreeNodes[CurrentNode]->ColGrid.DrawGridCell(pi, pj, pk, view);
								OctTreeNodes[CurrentNode]->ColGrid.DrawCellCollisionSurfaces(pi, pj, pk,view);
								
							}

						}

						// ----------------------------------------------------------------
						//

						void DrawCurrentNode(vml::views::View *view)
						{

							if (view == nullptr)
								vml::os::Error("OctTree DebugRender : Null matrix cam for mesh directional light rendering");

							if (OctTreeNodes[CurrentNode]->IsVisible())
							{
								OctTreeNodes[CurrentNode]->DrawAABBox(vml::colors::Blue,view);
							}

							glm::vec3 lightcolor = LightColors[0] * LightPower[0];
							LightPositionsTransformed[0] = glm::vec3(view->GetView() * glm::vec4(LightPositions[0].x, LightPositions[0].y, LightPositions[0].z, 1));
							pbrLights = 1;

							GLuint shaderProgram = PBRShader->GetID();

							glUseProgram(shaderProgram);

							// set shader locations

							glUniformMatrix4fv(PBRShader->GetViewMatrixLocation(), 1, GL_FALSE, Root->GetVptr());
							glUniformMatrix4fv(PBRShader->GetProjectionMatrixLocation(), 1, GL_FALSE, Root->GetPptr());
							glUniformMatrix4fv(PBRShader->GetModelMatrixLocation(), 1, GL_FALSE, Root->GetMptr());
							glUniformMatrix3fv(PBRShader->GetNormalMatrixLocation(), 1, GL_FALSE, Root->GetNptr());
							glUniformMatrix4fv(PBRShader->GetModelViewMatrixLocation(), 1, GL_FALSE, Root->GetMVptr());
							glUniformMatrix4fv(PBRShader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, Root->GetMVPptr());

							// lights

							glUniform3f(LightPositionsLocation[0], LightPositionsTransformed[0].x, LightPositionsTransformed[0].y, LightPositionsTransformed[0].z);
							glUniform3f(LightColorsLocation[0], lightcolor.x, lightcolor.y, lightcolor.z);
							glUniform1ui(LightCountLocation, pbrLights);

							glUniform3f(PBRShader->GetAlbedoLocation(), PBRMaterial.Albedo.r, PBRMaterial.Albedo.g, PBRMaterial.Albedo.b);
							glUniform1f(PBRShader->GetAOLocation(), PBRMaterial.AO);
							glUniform1f(PBRShader->GetMetallicLocation(), PBRMaterial.Metallic);
							glUniform1f(PBRShader->GetRoughnessLocation(), PBRMaterial.Roughness);

							glEnable(GL_CULL_FACE);
							glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

							if (OctTreeNodes[CurrentNode]->IsLeaf())
							{

								// draw mesh

								glBindVertexArray(OctTreeNodes[CurrentNode]->GetVAOid());

								glDrawElements(
									GL_TRIANGLES,									// mode
									OctTreeNodes[CurrentNode]->GetVAOIndicesCount(),			// count
									GL_UNSIGNED_INT,								// type
									(void*)0										// element array buffer offset
								);

								glBindVertexArray(0);
								glBindBuffer(GL_ARRAY_BUFFER, 0);
								glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

							}

							glUseProgram(0);

							// draw collision surfaces

							for (size_t i = 0; i < OctTreeNodes[CurrentNode]->CollisionSurfaces.size(); ++i)
							{
								vml::DebugRender.DrawTriangle(view,
															  OctTreeNodes[CurrentNode]->CollisionSurfaces[i].P0,
															  OctTreeNodes[CurrentNode]->CollisionSurfaces[i].P1,
															  OctTreeNodes[CurrentNode]->CollisionSurfaces[i].P2, vml::colors::Yellow);
							}


						}

						// ----------------------------------------------------------------
						//

						void Draw(vml::views::View *view)
						{
							if (view == nullptr)
								vml::os::Error("OctTree DebugRender : Null matrix cam for mesh directional light rendering");
							
							// setup shaders

							GLuint shaderProgram = PBRShader->GetID();

							glUseProgram(shaderProgram);

							// set shader locations
	
							glUniformMatrix4fv(PBRShader->GetViewMatrixLocation(), 1, GL_FALSE, Root->GetVptr());
							glUniformMatrix4fv(PBRShader->GetProjectionMatrixLocation(), 1, GL_FALSE, Root->GetPptr());
							glUniformMatrix4fv(PBRShader->GetModelMatrixLocation(), 1, GL_FALSE, Root->GetMptr());
							glUniformMatrix3fv(PBRShader->GetNormalMatrixLocation(), 1, GL_FALSE, Root->GetNptr());
							glUniformMatrix4fv(PBRShader->GetModelViewMatrixLocation(), 1, GL_FALSE, Root->GetMVptr());
							glUniformMatrix4fv(PBRShader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, Root->GetMVPptr());

							// lights

							for(size_t i=0; i<pbrLights; ++i)
							{
								glm::vec3 lightcolor = LightColors[i] * LightPower[i];
								LightPositionsTransformed[i] = glm::vec3(view->GetView() * glm::vec4(LightPositions[i].x, LightPositions[i].y, LightPositions[i].z, 1));
								glUniform3f(LightPositionsLocation[i], LightPositionsTransformed[i].x, LightPositionsTransformed[i].y, LightPositionsTransformed[i].z);
								glUniform3f(LightColorsLocation[i], lightcolor.x, lightcolor.y, lightcolor.z);
								glUniform1i(LightTypeLocation[i], LightType[i]);
							}
							
							glUniform1ui(LightCountLocation, pbrLights);

							glUniform3f(PBRShader->GetAlbedoLocation(), PBRMaterial.Albedo.r, PBRMaterial.Albedo.g, PBRMaterial.Albedo.b);
							glUniform1f(PBRShader->GetAOLocation(), PBRMaterial.AO);
							glUniform1f(PBRShader->GetMetallicLocation(), PBRMaterial.Metallic);
							glUniform1f(PBRShader->GetRoughnessLocation(), PBRMaterial.Roughness);

							glEnable(GL_CULL_FACE);
							
							glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

							for (size_t j = 0; j < RenderedNodesCount; ++j)
							{

									// draw mesh

									glBindVertexArray(RenderedNodes[j]->GetVAOid());

									glDrawElements(
													GL_TRIANGLES,									// mode
													RenderedNodes[j]->GetVAOIndicesCount(),			// count
													GL_UNSIGNED_INT,								// type
													(void*)0										// element array buffer offset
												);

									glBindVertexArray(0);
									glBindBuffer(GL_ARRAY_BUFFER, 0);
									glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

							}

							glUseProgram(0);

						}

						// ----------------------------------------------------------------
						//

						void DrawDebug(vml::views::View *view)
						{
							if (view == nullptr)
								vml::os::Error("OctTree DebugRender : Null matrix cam for mesh directional light rendering");


							//for (size_t i = 0; i < OctTreeNodes.size(); ++i)
							//{
							//	if (OctTreeNodes[i]->IsVisible())
							//	{
							//		OctTreeNodes[i]->DrawAABBox(view);
							//	}
							//}

							// setup shaders

							GLuint shaderProgram = PBRShader->GetID();

							glUseProgram(shaderProgram);

							// set shader locations

							glUniformMatrix4fv(PBRShader->GetViewMatrixLocation(), 1, GL_FALSE, Root->GetVptr());
							glUniformMatrix4fv(PBRShader->GetProjectionMatrixLocation(), 1, GL_FALSE, Root->GetPptr());
							glUniformMatrix4fv(PBRShader->GetModelMatrixLocation(), 1, GL_FALSE, Root->GetMptr());
							glUniformMatrix3fv(PBRShader->GetNormalMatrixLocation(), 1, GL_FALSE, Root->GetNptr());
							glUniformMatrix4fv(PBRShader->GetModelViewMatrixLocation(), 1, GL_FALSE, Root->GetMVptr());
							glUniformMatrix4fv(PBRShader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, Root->GetMVPptr());

							// lights

							for (size_t i = 0; i < pbrLights; ++i)
							{
								glm::vec3 lightcolor = LightColors[i] * LightPower[i];
								LightPositionsTransformed[i] = glm::vec3(view->GetView() * glm::vec4(LightPositions[i].x, LightPositions[i].y, LightPositions[i].z, 1));
								glUniform3f(LightPositionsLocation[i], LightPositionsTransformed[i].x, LightPositionsTransformed[i].y, LightPositionsTransformed[i].z);
								glUniform3f(LightColorsLocation[i], lightcolor.x, lightcolor.y, lightcolor.z);
								glUniform1i(LightTypeLocation[i], LightType[i]);
							}

							glUniform1ui(LightCountLocation, pbrLights);

							glUniform3f(PBRShader->GetAlbedoLocation(), PBRMaterial.Albedo.r, PBRMaterial.Albedo.g, PBRMaterial.Albedo.b);
							glUniform1f(PBRShader->GetAOLocation(), PBRMaterial.AO);
							glUniform1f(PBRShader->GetMetallicLocation(), PBRMaterial.Metallic);
							glUniform1f(PBRShader->GetRoughnessLocation(), PBRMaterial.Roughness);

							glEnable(GL_CULL_FACE);

							glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

							for (size_t j = 0; j < RenderedNodesCount; ++j)
							{

								// draw mesh

								glBindVertexArray(RenderedNodes[j]->GetVAOid());

								glDrawElements(
									GL_TRIANGLES,									// mode
									RenderedNodes[j]->GetVAOIndicesCount(),			// count
									GL_UNSIGNED_INT,								// type
									(void*)0										// element array buffer offset
								);

								glBindVertexArray(0);
								glBindBuffer(GL_ARRAY_BUFFER, 0);
								glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

							}

							glUseProgram(0);

							// draw current node 

							DrawCurrentNode(view);

							/*
							for (size_t i = 0; i < LevelTriangleArray.size(); ++i)
							{
								int i0 = LevelTriangleArray[i].GetI1();
								int i1 = LevelTriangleArray[i].GetI2();
								int i2 = LevelTriangleArray[i].GetI3();
								if (LevelTriangleArray[i].GetCollisionFlag() == 1)
								{
									glm::vec3 V0 = glm::vec3(LevelVertexArray[i0].Pos[0], LevelVertexArray[i0].Pos[1], LevelVertexArray[i0].Pos[2]);
									glm::vec3 V1 = glm::vec3(LevelVertexArray[i1].Pos[0], LevelVertexArray[i1].Pos[1], LevelVertexArray[i1].Pos[2]);
									glm::vec3 V2 = glm::vec3(LevelVertexArray[i2].Pos[0], LevelVertexArray[i2].Pos[1], LevelVertexArray[i2].Pos[2]);
									vml::DebugRender.DrawTriangle(V0, V1, V2, vml::colors::Yellow, view);
								}
							}
							*/
						}

						// ----------------------------------------------------------------
						//
						
						bool Load(const std::string &resourcefilename)
						{
							// clean everything

							ReleaseAll();
							
							// load mesh , path is embedded into filename ,no args needed

							std::string filename = vml::strings::StringUtils::TrimAndLower(resourcefilename);

							std::string ext = vml::strings::SplitPath::GetExtension(filename).c_str();

							if (ext != "lvl")
								vml::os::Error("Level builder : Wrong extension ' %s '", filename.c_str());

							//	 vml::CMessage::Trace(L"%s\n",vml::strings::convert::ToWString(ResourceFileName).c_str());

							FILE *stream;

							// models are loaded according to the model's path

							errno_t err = fopen_s(&stream, filename.c_str(), "rb");

							if (err == 0)
							{

								unsigned int flags;
								unsigned int vertices;
								unsigned int surfaces;
								unsigned int p1, p2, p3;
								float p[4];
								float n[3];
								float c[4];
								float t[2];
								float radius;
								float Min[4];
								float Max[4];

								// fill filenames

								ResourceFileName    = filename;
								ResourceFileNameExt = ext;

								// read number of vertices

								fread(&vertices, sizeof(unsigned int), 1, stream);

								for (size_t i = 0; i < vertices; i++)
								{

									fread(&p, sizeof(float), 4, stream);
									fread(&n, sizeof(float), 3, stream);
									fread(&t, sizeof(float), 2, stream);
									fread(&c, sizeof(float), 4, stream);

								//	  CMessage::Trace("Add ( %f, %f, %f, %f  ,  %f, %f, %f  ,  %f, %f  ,  %f ,%f, %f, %f ); \n",
								//					   p[0] , p[1]  , p[2] , p[3],
								//					   n[0] , n[1]  , n[2] ,
								//					   t[0] , t[1] ,
								//					   c[0] , c[1]  , c[2] , c[3] );
									
									vml::meshes::Vertex3d v;
								
									v.Pos[0] = p[0];
									v.Pos[1] = p[1];
									v.Pos[2] = p[2];
									v.Pos[3] = 1.0f;

									v.Normal[0] = n[0];
									v.Normal[1] = n[1];
									v.Normal[2] = n[2];

									v.UV[0] = t[0];
									v.UV[1] = t[1];

									v.Color[0] = c[0];
									v.Color[1] = c[1];
									v.Color[2] = c[2];
									v.Color[3] = c[3];

									v.Padding[0] = 0;
									v.Padding[1] = 0;
									v.Padding[2] = 0;
									v.Padding[3] = 0;
									v.Padding[4] = 0;
									v.Padding[5] = 0;
									v.Padding[6] = 0;
									v.Padding[7] = 0;
									v.Padding[8] = 0;
									v.Padding[9] = 0;
									v.Padding[10] = 0;
									v.Padding[11] = 0;

									LevelVertexArray.emplace_back(v);
							
								}
								
								LevelVertices = vertices;

								// read surfaces

								fread(&surfaces, sizeof(unsigned int), 1, stream);

								// CMessage::Trace("surfaces: %d\n",surfaces );

								for (size_t i = 0; i < surfaces; i++)
								{
									fread(&p1, sizeof(unsigned int), 1, stream);
									fread(&p2, sizeof(unsigned int), 1, stream);
									fread(&p3, sizeof(unsigned int), 1, stream);
									fread(&flags, sizeof(unsigned int), 1, stream);

									//	CMessage::Trace("%d : p1 %d p2 %d p3 %d bitflag %d\n",i,p1,p2,p3,flags );

									// if flags is 0, the surfaces a level mesh , 
									// if flags is 1 it is also a level mesh but 
									// the surfaces acts also as collison mesh
									// if flag is 2 the surfaces is a nav surfaces

									if (flags == 0) AddLevelSurface(p1, p2, p3, 0);
									if (flags == 1) AddLevelSurface(p1, p2, p3, 1);
									if (flags == 2)	NavMesh.AddNavMeshSurface(LevelVertexArray[p1], LevelVertexArray[p2], LevelVertexArray[p3]);
								}

								// read metrics

								fread(&Min, sizeof(float), 3, stream);
								fread(&Max, sizeof(float), 3, stream);
								fread(&radius, sizeof(float), 1, stream);

								// fill metrics data

								LevelBoundingBoxMin = glm::vec3(Min[0], Min[1], Min[2]);
								LevelBoundingBoxMax = glm::vec3(Max[0], Max[1], Max[2]);
								LevelBoundingBoxExtents = LevelBoundingBoxMax - LevelBoundingBoxMin;
								LevelRadius = radius;
								
								// sets mesh as finalized

								vml::bits32::SetToTrue(Flags, FINALIZED);
						
	//							vml::CMessage::Trace("navmesh surfaces %d\n", NavMesh.GetSurfaceCount());

								// close stream

								if (fclose(stream) != 0)
									vml::os::Error("Level builder : Cannot close %s", ResourceFileName.c_str());

								return true;
							}
							else
							{
								vml::os::Error("Level builder : Cannot load mesh ' %s ' ( error code : %d )", ResourceFileName.c_str(), err);
							}
							
							Log.Out("Octree", "Loaded level", ResourceFileName.c_str());

							return false;
						}

						// ----------------------------------------------------------------
						//

						bool Go()
						{
							if (!vml::bits32::Get(Flags, FINALIZED))
								vml::os::Error("OctTree Go : Load a Map first");
							
							if ( Root!=nullptr )
								vml::os::Error("OctTree Go : Level already loaded");

							glm::vec3 scale(10, 10, 10);

							ScaleMesh(glm::vec3(scale));

							// create root node
							
							Root = new OctTreeNode(nullptr, 0, GetLevelBoundingBoxMin(), GetLevelBoundingBoxMax());
							
							// put in the first place in the node list

							OctTreeNodes.emplace_back(Root);

							// build octree

							LeafNodes = 0;
														
							RecurseNode(Root, LevelTriangleArray);
							
							// allocate node stack

							CreateStack();
					
							// create collision surfaces cache
							// and mtvs array

							CreateCollisionSurfacesCache();

							// compute nav mesh bounding box
							// the final value is navmesh depth

							NavMesh.Go(ResourceFileName,scale, 200);
							
							// release memory
							
							LevelVertexArray.clear();

							LevelTriangleArray.clear();
							
							// load shaders

							DebugShader = vml::ShaderStore->Load("debug\\debug_single_color.shd");

							PBRShader= vml::ShaderStore->Load("pbr\\pbr_point_light.shd");		

							GLuint shaderProgram = PBRShader->GetID();

							glUseProgram(shaderProgram);

							// get shader locations

							std::string text;

							for (int i = 0; i < 32; ++i)
							{
								text = "lightPositions[" + vml::strings::StringConverter::FromIntToString(i) + "]";
								LightPositionsLocation[i] = glGetUniformLocation(shaderProgram, text.c_str());
								text = "lightType[" + vml::strings::StringConverter::FromIntToString(i) + "]";
								LightTypeLocation[i] = glGetUniformLocation(shaderProgram, text.c_str());
								text = "lightColors[" + vml::strings::StringConverter::FromIntToString(i) + "]";
								LightColorsLocation[i] = glGetUniformLocation(shaderProgram, text.c_str());
							}

							LightCountLocation      = glGetUniformLocation(shaderProgram, "lightCount");

							glUseProgram(0);

							vml::bits32::SetToTrue(Flags, COMPILED);
							
							// uncomment this in case of crash in the navcode

						//	NavMesh.GenerateFile();
						
							return true;
						}

						//------------------------------------------------------------------
						// drops model to floor ( 0 position in y axis )

						void DropToFloor()
						{
							if (!vml::bits32::Get(Flags, COMPILED))
								vml::os::Error("OctTree Compile octree first");
							Position.y -= Root->GetBoundingBoxMin().y;
						}

						// ---------------------------------------------------------------
						// dumps light info
	
						const std::string DumpLightInfoToString()
						{
							if (!vml::bits32::Get(Flags, FINALIZED))
								vml::os::Error("OctTree MeshBuilder : Cannot dump, mesh %s is not initted", ResourceFileName.c_str());

							// dump mesh

							size_t i = 0;

							std::string text;
							
							text += vml::strings::StringFormat::Text("Light : {0}\n", i);
							text += vml::strings::StringFormat::Text("Radius : {0}\n", LightPower[i]);
							text += vml::strings::StringFormat::Text("Pos : {0} , {1} , {2}\n", LightPositions[i].x, LightPositions[i].y, LightPositions[i].z);
							text += vml::strings::StringFormat::Text("Col : {0} , {1} , {2}\n", LightColors[i].x, LightColors[i].y, LightColors[i].z);
							text += vml::strings::StringFormat::Text("Albedo : {0} , {1} , {2}\n", PBRMaterial.Albedo.x, PBRMaterial.Albedo.y, PBRMaterial.Albedo.z);
							text += vml::strings::StringFormat::Text("Ao : {0}\n", PBRMaterial.AO);
							text += vml::strings::StringFormat::Text("Metallic : {0}\n", PBRMaterial.Metallic);
							text += vml::strings::StringFormat::Text("Roughness : {0}\n", PBRMaterial.Roughness);

							return text;
						}

						// ----------------------------------------------------------------
						// ctor / dtor

						OctTree()
						{
							Root					       = nullptr;
							Stack					       = nullptr;
							RenderedNodes			       = nullptr;
							DebugShader				       = nullptr;
							PBRShader				       = nullptr;
							CollisionSurfacesCacheArray    = nullptr;
							MTVSArray					   = nullptr;
							StackCounter			       = 0;
							MaxSurfaces				       = 2500;					// maxmimum number of surfaces per node
							LeafNodes				       = 0;
							RenderedNodesCount		       = 0;
							RenderedNodeRatio		       = 0;
							Flags					       = 0;
							ResourceFileName			   = "";
							ResourceFileNameExt			   = "";
							CurrentNode					   = 0;
							MTVSs						   = 128;					// maxmimum number of mtvs
							MTVSCount					   = 0;
							CollisionSurfacesCacheCount    = 0;
							M						       = glm::mat4(1);
							V						       = glm::mat4(1);
							P						       = glm::mat4(1);
							MV					 	       = glm::mat4(1);
							MVP				 		       = glm::mat4(1);
							N						       = glm::mat3(1);
							Position				       = glm::vec3(0, 0, 0);
							
							LevelBoundingBoxMin		       = glm::vec3(0, 0, 0);
							LevelBoundingBoxMax		       = glm::vec3(0, 0, 0);
							LevelBoundingBoxExtents	       = glm::vec3(0, 0, 0);
							LevelSurfaces			       = 0;
							LevelVertices			       = 0;
							LevelRadius				       = 0;

							LightPositions[0] = glm::vec3(-2.35f, -60.0f, 1750.0f);
							LightType[0]	  = 1;											// 1 is for point light , 0 for directinal 
							LightPower[0]	  = 534000.0f;
							LightColors[0]	  = glm::vec3(1, 1, 1);
							pbrLights		  = 1;

							PBRMaterial.Albedo	  = glm::vec3(0.5f, 0.0f, 0);
							PBRMaterial.AO		  = 0.5f;
							PBRMaterial.Metallic  = 1.0f;
							PBRMaterial.Roughness = 0.5f;

						}

						~OctTree()
						{
							ReleaseAll();
						}

				};

	}
}

