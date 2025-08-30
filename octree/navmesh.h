#pragma once

#include <queue>

//////////////////////////////////////////////////////////////
//	2d navmesh

namespace vml
{
	namespace octree
	{

		//////////////////////////////////////////////////////////////
		//	navigation mesh computation

		class NavMesh
		{

			private:

				// ----------------------------------------------------------
				//

				GLuint							     VAOid;						// vertex array object id
				size_t							     VAOIndices;				// vao indices
				GLuint							     VertexBufferObject;		// vertex buffer object
				GLuint							     IndexBufferObject;			// surface index buffer object
				std::string							 FileNamePath;
				std::string							 FileName;
				std::string							 ResourceFileName;
				int								   **DistMatrix;
				int								   **ParentMatrix;
				int								    *Path;
				int								    *Stack;
				std::vector<int>					*AdjList;
				int									 PathCount;

				// ----------------------------------------------------------
				// intersection between bounding boxes tests

				unsigned int AABBoxVsAABBox2D(const glm::vec2 &bmin1, const glm::vec2 &bmax1,
											  const glm::vec2 &bmin2, const glm::vec2 &bmax2)
				{

					// check if the first bounding box is entirely inside the second bounding box

					if ((bmin1.x >= bmin2.x && bmax1.x <= bmax2.x) &&
						(bmin1.y >= bmin2.y && bmax1.y <= bmax2.y))
						return vml::geo3d::intersections::AABBOX_FIRST_INSIDE_SECOND;

					// check if the second bounding box is entirely inside the first bounding box

					if ((bmin2.x >= bmin1.x && bmax2.x <= bmax1.x) &&
						(bmin2.y >= bmin1.y && bmax2.y <= bmax1.y))
						return vml::geo3d::intersections::AABBOX_SECOND_INSIDE_FIRST;

					// check if bounding box is out of second bounding box

					if ((bmax2.x < bmin1.x || bmin2.x > bmax1.x) ||
						(bmax2.y < bmin1.y || bmin2.y > bmax1.y))
						return vml::geo3d::intersections::AABBOX_DISJOINT;

					// if we get here bounding boxes are intersecting each ohter

					return vml::geo3d::intersections::AABBOX_INTERSECTED;

				}

				// ----------------------------------------------------------

				bool IsPointOnLine(const glm::vec2 &a, const glm::vec2 &b, const glm::vec2 &p)
				{
					glm::vec2 u = b - a;
					float denum = u.x*u.x + u.y*u.y;
					glm::vec2 v = p - a;
					float num = (-u.y*v.x + u.x*v.y) / denum;
					if (num >= -vml::math::EPSILON && num <= vml::math::EPSILON)
						return true;
					return false;
				}

				// ----------------------------------------------------------

				bool IsPointInsideInterval(const glm::vec2 &a, const glm::vec2 &b, const glm::vec2 &p)
				{
					glm::vec2 u = b - a;
					float denum = u.x*u.x + u.y*u.y;
					glm::vec2 v = p - a;
					float num = (u.x*v.x + u.y*v.y) / denum;
					return num >= -vml::math::EPSILON && num <= 1.0f + vml::math::EPSILON;
				}

				// ----------------------------------------------------------

				bool TriCheck0(const glm::vec2 &t1a, const glm::vec2 &t1b, const glm::vec2 &t2a, const glm::vec2 &t2b)
				{

					bool f1 = IsPointOnLine(t1a, t1b, t2a);
					bool f2 = IsPointOnLine(t1a, t1b, t2b);

					if (f1 && f2)
					{

						f1 = IsPointInsideInterval(t1a, t1b, t2a);
						f2 = IsPointInsideInterval(t1a, t1b, t2b);

						if (f1 && !f2)
						{

							bool f3 = IsPointInsideInterval(t2a, t2b, t1a);
							bool f4 = IsPointInsideInterval(t2a, t2b, t1b);

							if (f3 && !f4)
							{
								if ( ((t1a - t2a).x >= -vml::math::EPSILON && (t1a - t2a).x <= vml::math::EPSILON) && 
									 ((t1a - t2a).y >= -vml::math::EPSILON && (t1a - t2a).y <= vml::math::EPSILON) )
								{
									return false;
								}
							}

							if (!f3 && f4)
							{
								if ( ((t1b - t2a).x >= -vml::math::EPSILON && (t1b - t2a).x <= vml::math::EPSILON) && 
									 ((t1b - t2a).y >= -vml::math::EPSILON && (t1b - t2a).y <= vml::math::EPSILON) )
								{
									return false;
								}
							}

						}

						if (!f1 && f2)
						{

							bool f3 = IsPointInsideInterval(t2a, t2b, t1a);
							bool f4 = IsPointInsideInterval(t2a, t2b, t1b);

							if (!f3 && f4)
							{
								if ( ((t1b - t2b).x >= -vml::math::EPSILON && (t1b - t2b).x <= vml::math::EPSILON) && 
									 ((t1b - t2b).y >= -vml::math::EPSILON && (t1b - t2b).y <= vml::math::EPSILON) )
								{
									return false;
								}
							}

							if (f3 && !f4)
							{
								if ( ((t2b - t1a).x >= -vml::math::EPSILON && (t2b - t1a).x <= vml::math::EPSILON) && 
									 ((t2b - t1a).y >= -vml::math::EPSILON && (t2b - t1a).y <= vml::math::EPSILON) )
								{
									return false;
								}
							}

						}

						if (f1 || f2) return true;

					}

					// first triangle side contained in the second triangle side

					if (IsPointOnLine(t2a, t2b, t1a) && IsPointOnLine(t2a, t2b, t1b))
					{
						if (IsPointInsideInterval(t2a, t2b, t1a) || IsPointInsideInterval(t2a, t2b, t1b))
						{
							return true;
						}
					}

					return false;

				}

				// ----------------------------------------------------------
				// check if two triangles collide

				int TriCheck( const glm::vec2 &p1, const glm::vec2 &p2, const glm::vec2 &p3,
							  const glm::vec2 &q1, const glm::vec2 &q2, const glm::vec2 &q3)
				{
					
					if (TriCheck0(p1, p2, q1, q2)) return 1;
					if (TriCheck0(p1, p2, q2, q3)) return 2;
					if (TriCheck0(p1, p2, q3, q1)) return 3;

					if (TriCheck0(p2, p3, q1, q2)) return 4;
					if (TriCheck0(p2, p3, q2, q3)) return 5;
					if (TriCheck0(p2, p3, q3, q1)) return 6;

					if (TriCheck0(p3, p1, q1, q2)) return 7;
					if (TriCheck0(p3, p1, q2, q3)) return 8;
					if (TriCheck0(p3, p1, q3, q1)) return 9;

					return 0;
				}
				
				// ------------------------------------------------------------------
				//

				void ComputeBoundingBox()
				{
					BoundingBoxMin = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
					BoundingBoxMax = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

					for (size_t i = 0; i < VertexArray.size(); i++)
					{
						if (VertexArray[i].Pos[0] <= BoundingBoxMin.x) BoundingBoxMin.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] <= BoundingBoxMin.y) BoundingBoxMin.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] <= BoundingBoxMin.z) BoundingBoxMin.z = VertexArray[i].Pos[2];
						if (VertexArray[i].Pos[0] >= BoundingBoxMax.x) BoundingBoxMax.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] >= BoundingBoxMax.y) BoundingBoxMax.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] >= BoundingBoxMax.z) BoundingBoxMax.z = VertexArray[i].Pos[2];
					}

					BoundingBoxExtents = BoundingBoxMax - BoundingBoxMin;

					// create bounding box vertices

					AlignedBoundingBox[0].x = BoundingBoxMin.x;
					AlignedBoundingBox[0].y = BoundingBoxMin.y;
					AlignedBoundingBox[0].z = BoundingBoxMin.z;

					AlignedBoundingBox[1].x = BoundingBoxMax.x;
					AlignedBoundingBox[1].y = BoundingBoxMin.y;
					AlignedBoundingBox[1].z = BoundingBoxMin.z;

					AlignedBoundingBox[2].x = BoundingBoxMax.x;
					AlignedBoundingBox[2].y = BoundingBoxMax.y;
					AlignedBoundingBox[2].z = BoundingBoxMin.z;

					AlignedBoundingBox[3].x = BoundingBoxMin.x;
					AlignedBoundingBox[3].y = BoundingBoxMax.y;
					AlignedBoundingBox[3].z = BoundingBoxMin.z;

					AlignedBoundingBox[4].x = BoundingBoxMin.x;
					AlignedBoundingBox[4].y = BoundingBoxMin.y;
					AlignedBoundingBox[4].z = BoundingBoxMax.z;

					AlignedBoundingBox[5].x = BoundingBoxMax.x;
					AlignedBoundingBox[5].y = BoundingBoxMin.y;
					AlignedBoundingBox[5].z = BoundingBoxMax.z;

					AlignedBoundingBox[6].x = BoundingBoxMin.x;
					AlignedBoundingBox[6].y = BoundingBoxMax.y;
					AlignedBoundingBox[6].z = BoundingBoxMax.z;

					AlignedBoundingBox[7].x = BoundingBoxMax.x;
					AlignedBoundingBox[7].y = BoundingBoxMax.y;
					AlignedBoundingBox[7].z = BoundingBoxMax.z;
				}

				// -------------------------------------------------------------
				// Performs BFS on given node, also prints distance array and parent array.
				// Set distance array to infinite for all nodes and parent to -1. Set distance
				// of parent node to zero and push to the queue. Take it out of queue and push
				// all the reachable nodes from current node to queue.
				// Also set the distance of the current node as the distance of its parent node
				// plus one assuming all the distances are one instead of another same value.
				// Set parent of current node to the node that was taken out of queue.

				void BFS(int s)
				{

					for (int i = 0; i < TriangleArray.size(); ++i)
					{
						DistMatrix[s][i] = MAXINT32;
						ParentMatrix[s][i] = -1;
					}

					// compute paths from StartNode 
					// to every other node in the graph

					DistMatrix[s][s] = 0;

					std::queue<int> Q;

					Q.push(s);

					while (!Q.empty())
					{

						int u = Q.front();

						Q.pop();

						for (auto it = AdjList[u].begin(); it != AdjList[u].end(); ++it)
						{
							if (DistMatrix[s][(*it)] == MAXINT32)
							{

								Q.push(*it);

								DistMatrix[s][(*it)] = DistMatrix[s][u] + 1;

								ParentMatrix[s][(*it)] = u;

							}
						}
					}

				}

				// ------------------------------------------------------------------
				//

				void ComputeTriangleLinks(int triid)
				{
					OctTreeSurface *atri = &TriangleArray[triid];

					int i1 = atri->GetI1();
					int i2 = atri->GetI2();
					int i3 = atri->GetI3();

					glm::vec3 p1 = glm::vec3(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
					glm::vec3 p2 = glm::vec3(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i1].Pos[2]);
					glm::vec3 p3 = glm::vec3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i1].Pos[2]);

					// get 2d bounding box since the nav mesh is projected into a 2d plane

					glm::vec2 bmin1 = glm::vec2(atri->GetBoundingBoxMin().x, atri->GetBoundingBoxMin().y);
					glm::vec2 bmax1 = glm::vec2(atri->GetBoundingBoxMax().x, atri->GetBoundingBoxMax().y);

					for (size_t i = 0; i < TriangleArray.size(); ++i)
					{

						if (i != triid)
						{

							OctTreeSurface *btri = &TriangleArray[i];

							int i1 = btri->GetI1();
							int i2 = btri->GetI2();
							int i3 = btri->GetI3();

							glm::vec3 q1 = glm::vec3(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
							glm::vec3 q2 = glm::vec3(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i1].Pos[2]);
							glm::vec3 q3 = glm::vec3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i1].Pos[2]);

							// get 2d bounding box since the nav mesh is projected into a 2d plane

							glm::vec2 bmin2 = glm::vec2(btri->GetBoundingBoxMin().x, btri->GetBoundingBoxMin().y);
							glm::vec2 bmax2 = glm::vec2(btri->GetBoundingBoxMax().x, btri->GetBoundingBoxMax().y);

							// check intersections between the two bouding boxes

							if (AABBoxVsAABBox2D(bmin1, bmax1, bmin2, bmax2) != vml::geo3d::intersections::AABBOX_DISJOINT)
							{
								if (TriCheck(glm::vec2(p1.x, p1.y), glm::vec2(p2.x, p2.y), glm::vec2(p3.x, p3.y),
									         glm::vec2(q1.x, q1.y), glm::vec2(q2.x, q2.y), glm::vec2(q3.x, q3.y)) != 0)
								{
									atri->AddTriangleLink(btri);
								}
							}
						}
					}
				}

				// -------------------------------------------------------------

				void GraphReleaseAll()
				{
					if (Path)
					{
						delete[] Path;
						Path = nullptr;
					}
					
					if (DistMatrix)
					{
						for (size_t i = 0; i < TriangleArray.size(); ++i)
							delete DistMatrix[i];
						delete DistMatrix;
						DistMatrix = nullptr;
					}

					if (ParentMatrix)
					{
						for (size_t i = 0; i < TriangleArray.size(); ++i)
							delete ParentMatrix[i];
						delete ParentMatrix;
						ParentMatrix = nullptr;
					}

					if (AdjList)
					{
						delete[] AdjList;
						AdjList = nullptr;
					}

					if (Stack)
					{
						delete[] Stack;
						Stack = nullptr;
					}

				}

				// ------------------------------------------------------------------
				//

				void ComputeWalkableNavGraph()
				{
					for (size_t i = 0; i < TriangleArray.size(); ++i)
						TriangleArray[i].ClearLinks();

					// compute triangle links

					for (size_t i = 0; i < TriangleArray.size(); ++i)
						ComputeTriangleLinks(i);

					// compute bounding box

					ComputeBoundingBox();

					// clear data

					for (size_t i = 0; i < TriangleArray.size(); ++i)
					{
						OctTreeSurface *atri = &TriangleArray[i];
						atri->IntersectionFlag = 0;
						atri->Visited = 0;
					}
					
					// release path memory

					GraphReleaseAll();

					// compute path finding

					int s = TriangleArray.size();

					// preprocess data structures

					Path = new int[s];
					Stack = new int[s*2];

					DistMatrix = new int*[s];
					for (size_t i = 0; i < s; ++i)
						DistMatrix[i] = new int[s];

					ParentMatrix = new int*[s];
					for (size_t i = 0; i < s; ++i)
						ParentMatrix[i] = new int[s];

					// allocate memory for adiacency list

					AdjList = new std::vector<int>[s];

					// build data struct

					for (size_t k = 0; k < s; ++k)
					{

						int src = TriangleArray[k].GetId();

						for (size_t j = 0; j < TriangleArray[k].GetLinks().size(); ++j)
						{

							int dst = TriangleArray[k].GetLinks()[j]->GetId();

							AdjList[src].push_back(dst);

						}

					}

					// compute distance matrix

					for (size_t j = 0; j < s; ++j)
					{

						vml::os::Trace("Computing path matrix for node %d\n", j);

						BFS(j);

					}

					// compute how much memory has been usde by distance mtrix

					int mem = 2 * s * s * sizeof(int);

					vml::os::Trace("Memory : %d Kb (%f Mb)\n", mem,float(mem)/1024.0f/1024.0f);

				}

				// ---------------------------------------------------------------
				// 
				
				void ComputeAveragePath( glm::vec3 *avgpath, int &avgpathcount,bool usestartpoint, const glm::vec3 &startpos)
				{

					avgpathcount = 0;
			
					if (!usestartpoint)
						avgpath[avgpathcount++] = TriangleArray[Path[0]].GetCenter();
					else
						avgpath[avgpathcount++] = startpos;

				//	vml::os::Trace("%f %f %f %f\n", TriangleArray[Path[0]].GetCenter().x, TriangleArray[Path[0]].GetCenter().y, TriangleArray[Path[0]].GetCenter().z,ZDepth);

					for (int i = 0; i < PathCount - 1; ++i)
					{

						glm::vec3 a = TriangleArray[Path[i]].GetCenter();
						glm::vec3 b = TriangleArray[Path[i + 1]].GetCenter();
						glm::vec3 c = (a + b)*0.5f;

						avgpath[avgpathcount++] = c;
					}

					avgpath[avgpathcount++] = TriangleArray[Path[PathCount - 1]].GetCenter();

				}

			public:

				// ---------------------------------------------------------------
				// 

				std::vector<OctTreeSurface>			 TriangleArray;
				std::vector<vml::meshes::Vertex3d>   VertexArray;
				glm::vec3							 BoundingBoxMin;			// nav mesh bounding box minimum
				glm::vec3							 BoundingBoxMax;			// nav mesh bounding box maximum
				glm::vec3							 BoundingBoxExtents;		// nav mesh bounding box dimensions
				glm::vec3						     AlignedBoundingBox[8];		// aligned bounding box vertices
				float							     ZDepth;
				glm::vec3							 Scale;

				// ---------------------------------------------------------------
				// add a surface to this mesh

				bool AddNavMeshSurface(const vml::meshes::Vertex3d &p0, const vml::meshes::Vertex3d &p1, const vml::meshes::Vertex3d &p2)
				{
					// retrieve point coordinates and transform into glm vectors

					glm::vec3 v0 = glm::vec3(p0.Pos[0], p0.Pos[1], p0.Pos[2]);
					glm::vec3 v1 = glm::vec3(p1.Pos[0], p1.Pos[1], p1.Pos[2]);
					glm::vec3 v2 = glm::vec3(p2.Pos[0], p2.Pos[1], p2.Pos[2]);

					// check equal for points 

					if ((vml::math::ranges::CloseEnough(v0.x, v1.x) &&
						 vml::math::ranges::CloseEnough(v0.y, v1.y) &&
						 vml::math::ranges::CloseEnough(v0.z, v1.z)))
					{
						vml::os::Warning("Level builder : Coincident vertex V0 : %f %f %f , V1 %f %f %f", v0.x, v0.y, v0.z, v1.x, v1.y, v1.z);
						return false;
					}

					if ((vml::math::ranges::CloseEnough(v1.x, v2.x) &&
						 vml::math::ranges::CloseEnough(v1.y, v2.y) &&
						 vml::math::ranges::CloseEnough(v1.z, v2.z)))
					{
						vml::os::Warning("Level builder : Coincident vertex V1 : %f %f %f , V2 %f %f %f", v1.x, v1.y, v1.z, v2.x, v2.y, v2.z);
						return false;
					}

					if ((vml::math::ranges::CloseEnough(v0.x, v2.x) &&
						 vml::math::ranges::CloseEnough(v0.y, v2.y) &&
						 vml::math::ranges::CloseEnough(v0.z, v2.z)))
					{
						vml::os::Warning("Level builder : Coincident vertex V0 : %f %f %f , V2 %f %f %f", v0.x, v0.y, v0.z, v2.x, v2.y, v2.z);
						return false;
					}

					// if we get here triangle is not degenerated
					// so we can create a new surface and insert into the
					// surface array 
					// retrieve adjacency indices
					
					int pts;

					VertexArray.emplace_back(p0);
					pts = VertexArray.size();

					VertexArray.emplace_back(p1);
					pts = VertexArray.size();

					VertexArray.emplace_back(p2);
					pts = VertexArray.size();

					// here , '2' means that the triangle is a nav mesh triangle

					TriangleArray.emplace_back(OctTreeSurface(TriangleArray.size(), pts - 3, pts - 2, pts - 1, v0, v1, v2, 2));

					return true;
				}

				// ------------------------------------------------------------------
				//

				void DrawTriangle(vml::views::View *view, const glm::vec4 &col,int triid,bool drawlinks)
				{
					OctTreeSurface *atri = &TriangleArray[triid];
					
					int i1 = atri->GetI1();
					int i2 = atri->GetI2();
					int i3 = atri->GetI3();

					glm::vec3 p1 = glm::vec3(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
					glm::vec3 p2 = glm::vec3(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i1].Pos[2]);
					glm::vec3 p3 = glm::vec3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i1].Pos[2]);

					vml::DebugRender.DrawTriangle(view,p1, p2, p3, col);
					
					if (!drawlinks) return;

					const std::vector <OctTreeSurface*> &Links = atri->GetLinks();

					for (size_t i = 0; i < Links.size(); ++i)
					{

						OctTreeSurface *btri = Links[i];
						
						int i1 = btri->GetI1();
						int i2 = btri->GetI2();
						int i3 = btri->GetI3();

						glm::vec3 p1 = glm::vec3(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						glm::vec3 p2 = glm::vec3(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i1].Pos[2]);
						glm::vec3 p3 = glm::vec3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i1].Pos[2]);

						vml::DebugRender.DrawTriangle(view,p1, p2, p3, vml::colors::Grey);

					}
					
				}

				// ---------------------------------------------------------------
				// 

				void ReleaseAll()
				{
					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }

					BoundingBoxMin     = glm::vec3(0, 0, 0);
					BoundingBoxMax     = glm::vec3(0, 0, 0);
					BoundingBoxExtents = glm::vec3(0, 0, 0);

					AlignedBoundingBox[0] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[1] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[2] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[3] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[4] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[5] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[6] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[7] = glm::vec3(0, 0, 0);

					VAOIndices         = 0;
					VAOid              = 0;
					IndexBufferObject  = 0;
					VertexBufferObject = 0;
					FileNamePath       = "";
					FileName           = "";

					GraphReleaseAll();

					VertexArray.clear();
					TriangleArray.clear();
				
				}

				// ---------------------------------------------------------------
				// begin navmesh creation

				void Begin(const glm::vec3 &scale,const float zdepth)
				{
				
					Scale  = scale;
					ZDepth = zdepth;

					for (size_t i = 0; i < VertexArray.size(); ++i)
					{
						// scale 

						VertexArray[i].Pos[0] *= Scale.x;
						VertexArray[i].Pos[1] *= Scale.y;
						VertexArray[i].Pos[2] *= Scale.z;
					
						// translate

						VertexArray[i].Pos[2] += ZDepth;
					
					}
					
					// recompute triangle centers

					for (size_t i = 0; i < TriangleArray.size(); ++i)
					{
						OctTreeSurface *atri = &TriangleArray[i];

						int i1 = atri->GetI1();
						int i2 = atri->GetI2();
						int i3 = atri->GetI3();

						glm::vec3 a = glm::vec3(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						glm::vec3 b = glm::vec3(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i2].Pos[2]);
						glm::vec3 c = glm::vec3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i3].Pos[2]);

						TriangleArray[i].ComputeMetrics(a,b,c);
			
					}

				}

				// ---------------------------------------------------------------
				// 

				void Go(const std::string& filename, const glm::vec3 &scale, const float zdepth)
				{
					FileNamePath = vml::strings::SplitPath::GetDirectory(filename);
					FileName = vml::strings::SplitPath::GetTitle(vml::strings::SplitPath::GetName(filename)) + ".nav";
					ResourceFileName = vml::strings::StringUtils::TrimAndLower(FileNamePath + FileName);

					Begin(scale, zdepth*scale.z);

					ComputeWalkableNavGraph();
					
					CreateVAO();
				
				}

				// -------------------------------------------------------------

				unsigned int ComputePath3(int startnode, int endnode, 
							              glm::vec3 *avg, int &avgcount, 
							              bool usestartpoint, 
							              const glm::vec3 &startpoint)
				{

					PathCount = 0;
					
					avgcount = 0;

					if (startnode == endnode)
					{
						return 2;
					}

					if (DistMatrix[startnode][endnode] != MAXINT32)
					{

						Stack[0] = startnode;
						Stack[1] = endnode;

						int StackCount = 2;

						for (size_t i = 0; i < StackCount; i += 2)
						{

							if (Stack[i] == Stack[i + 1] || Stack[i + 1] == -1)
							{

								Path[PathCount++] = Stack[i];

								ComputeAveragePath(avg,avgcount,usestartpoint,startpoint);

								return 1;

							}
							else
							{

								Stack[StackCount++] = Stack[i];
								Stack[StackCount++] = ParentMatrix[startnode][Stack[i + 1]];

								Path[PathCount++] = Stack[i + 1];

							}
						}
					}

				//	vml::os::Trace("no path\n");

					return 0;
				}

				// -------------------------------------------------------------

				const int *GetPath() const
				{
					return Path;
				}

				// -------------------------------------------------------------

				int GetPathCount() const
				{
					return PathCount;
				}

				// -------------------------------------------------------------
				
				float GetZDepth() const 
				{
					return ZDepth; 
				}

				// -------------------------------------------------------------

				bool IsPlayerInNavMesh(const glm::vec3 &Ra,const glm::vec3 &Rb)
				{
					float eps = vml::math::EPSILON;
					glm::vec3 P;
					
					if (!vml::geo3d::intersections::RayTriangleIntr(glm::vec3(BoundingBoxMin.x, BoundingBoxMin.y, BoundingBoxMin.z),
																   glm::vec3(BoundingBoxMin.x, BoundingBoxMax.y, BoundingBoxMin.z),
																   glm::vec3(BoundingBoxMax.x, BoundingBoxMax.y, BoundingBoxMin.z),
																   Ra, Rb, P, eps)) 	
					
					if (!vml::geo3d::intersections::RayTriangleIntr(glm::vec3(BoundingBoxMin.x, BoundingBoxMin.y, BoundingBoxMin.z),
																   glm::vec3(BoundingBoxMax.x, BoundingBoxMax.y, BoundingBoxMin.z),
																   glm::vec3(BoundingBoxMax.x, BoundingBoxMin.y, BoundingBoxMin.z),
																   Ra, Rb, P, eps)) 	return false;

					return true;
				}

				// -------------------------------------------------------------
			
				bool FindPlayerPosition(const glm::vec3 &pos, int &triid)
				{
					float eps = vml::math::EPSILON;	

					glm::vec3 P;

					glm::vec3 Ra = pos;
					glm::vec3 Rb = pos + glm::vec3(0, 0, 10000);	// long vector pointing to infinite
					
					// check if player intersects navmesh bounding box

					if (!vml::geo3d::intersections::RayTriangleIntr(glm::vec3(BoundingBoxMin.x, BoundingBoxMin.y, BoundingBoxMin.z),
																	glm::vec3(BoundingBoxMin.x, BoundingBoxMax.y, BoundingBoxMin.z),
																	glm::vec3(BoundingBoxMax.x, BoundingBoxMax.y, BoundingBoxMin.z),
																	Ra, Rb, P, eps))
					{
						if (!vml::geo3d::intersections::RayTriangleIntr(glm::vec3(BoundingBoxMin.x, BoundingBoxMin.y, BoundingBoxMin.z),
																		glm::vec3(BoundingBoxMax.x, BoundingBoxMax.y, BoundingBoxMin.z),
																		glm::vec3(BoundingBoxMax.x, BoundingBoxMin.y, BoundingBoxMin.z),
																		Ra, Rb, P, eps))
						{
							
							return false;
						}
					}

					// check if ray intersects every triangle in the navmesh

					glm::vec3 V, D;
					float t, denum;
					int i1, i2, i3;

					D = Rb - Ra;

					triid = -1;

					glm::vec3 A, B, C;
					glm::vec3 Center, Normal;
					glm::vec3 Da, Db, Dc;

					for (size_t i = 0; i < TriangleArray.size(); ++i)
					{
						OctTreeSurface *atri = &TriangleArray[i];

						i1 = atri->GetI1();
						i2 = atri->GetI2();
						i3 = atri->GetI3();

						A = glm::vec3(VertexArray[i1].Pos[0], VertexArray[i1].Pos[1], VertexArray[i1].Pos[2]);
						B = glm::vec3(VertexArray[i2].Pos[0], VertexArray[i2].Pos[1], VertexArray[i2].Pos[2]);
						C = glm::vec3(VertexArray[i3].Pos[0], VertexArray[i3].Pos[1], VertexArray[i3].Pos[2]);
						Normal = atri->GetNormal();

						// enlarge triangle by a small epsilon to intercept ray
						
						Center = (A + B + C)*0.33f;
						Da = glm::normalize(A - Center);
						Db = glm::normalize(B - Center);
						Dc = glm::normalize(C - Center);
						t = 0.01f;
						A += Da * t;
						B += Db * t;
						C += Dc * t;
						
						// compute intersection with 
						// infinite plane
												
						t = dot(A - Ra, Normal);

						denum = dot(Normal, D);

						if (fabs(denum) < eps)
							denum = eps;

						t /= denum;

						// store intersection point

						P = Ra + t * D;

						// check which side the point lies on
						// respect segment a-b
						// computes the side tanget using
						// cross product between segmetn a-b
						// and normal

						V = cross(B - A, Normal);

						if (dot(V, A - P) > -eps)
						{

							// check whcih side the point lies on
							// respect segment c-b
							// computes the side tanget using
							// cross product between segmetn c-b
							// and normal

							V = cross(C - B, Normal);

							if (dot(V, B - P) > -eps)
							{
								// check whcih side the point lies on
								// respect segment a-c
								// computes the side tanget using
								// cross product between segmetn a-c
								// and normal

								V = cross(A - C, Normal);

								if (dot(V, C - P) > -eps)
								{
									triid = i;
									return true;
								}
							}
						}

					}

					return false;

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

					if (VertexArray.size() == 0 || TriangleArray.size() == 0)
						vml::os::Warning("Level builder : cannot create navmesh, null vertices or / and surfaces");

					std::vector<size_t> navmeshindexarray;

					// create array indices for vbo

					navmeshindexarray.resize(TriangleArray.size() * 3);

					for (size_t i = 0; i < TriangleArray.size(); ++i)
					{
						navmeshindexarray[i * 3    ] = TriangleArray[i].GetI1();
						navmeshindexarray[i * 3 + 1] = TriangleArray[i].GetI2();
						navmeshindexarray[i * 3 + 2] = TriangleArray[i].GetI3();
					}

					VAOIndices = navmeshindexarray.size();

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
					glBufferData(GL_ARRAY_BUFFER, VertexArray.size() * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

					// Create the Index Buffer Object

					glGenBuffers(1, &IndexBufferObject);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
					glBufferData(GL_ELEMENT_ARRAY_BUFFER, VAOIndices * sizeof(unsigned int), &navmeshindexarray[0], GL_STATIC_DRAW);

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

					// keep data since we need them
					// * do not uncomment *

					//	VertexArray.clear();
					//	TriangleArray.clear();
				}

				// ---------------------------------------------------------------
				// 

				void DrawPath(vml::views::View *view,float zdepth)
				{
					for (int i = 0; i < PathCount- 1; ++i)
					{
						glm::vec3 a = TriangleArray[Path[i  ]].GetCenter() + glm::vec3(0, 0, 1.0f);
						glm::vec3 b = TriangleArray[Path[i+1]].GetCenter() + glm::vec3(0, 0, 1.0f);
						vml::DebugRender.DrawLine(view,a, b, vml::colors::Green, vml::colors::Gray, false);
					//			//	vml::DebugRender.DrawArrow(a, b, vml::colors::Blue, engine.GetView(), 25.0f);
					}
				}

				// ---------------------------------------------------------------
				// 

				GLuint			 GetVAOid()			 const { return VAOid; }
				size_t			 GetVAOIndices()	 const { return VAOIndices; }
				const glm::vec3 &GetBoundingBoxMin() const { return BoundingBoxMin; }
				const glm::vec3 &GetBoundingBoxMax() const { return BoundingBoxMax; }
				const glm::vec3 &GetBoundingBoxExtents() const { return BoundingBoxExtents; }
				const OctTreeSurface *GetTriangleAt(int id) { return &TriangleArray[id]; }

				// ---------------------------------------------------------------
				// ctor / dtor

				NavMesh()
				{
					BoundingBoxMin        = glm::vec3(0, 0, 0);
					BoundingBoxMax        = glm::vec3(0, 0, 0);
					BoundingBoxExtents    = glm::vec3(0, 0, 0);
					AlignedBoundingBox[0] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[1] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[2] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[3] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[4] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[5] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[6] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[7] = glm::vec3(0, 0, 0);
					ZDepth                = 0.0f;
					Scale                 = glm::vec3(1, 1, 1);
					VAOIndices            = 0;
					VAOid                 = 0;
					IndexBufferObject     = 0;
					VertexBufferObject    = 0;
					DistMatrix			  = nullptr;
					ParentMatrix		  = nullptr;
					Path				  = nullptr;
					AdjList				  = nullptr;
					Stack				  = nullptr;
					PathCount			  = 0;
				}

				~NavMesh()
				{
					ReleaseAll();
				}

		};
	}
}
