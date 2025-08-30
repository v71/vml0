#pragma once

namespace vml
{
	namespace octree
	{
		//////////////////////////////////////////////////////////////////
			//	octree surface class

		class OctTreeSurface
		{
			private:

				// ---------------------------------------------------------------
				// private data

				int							 Id;
				int							 I1, I2, I3;
				float						 Area;
				glm::vec3					 Normal;
				glm::vec3					 BoundingBoxMin;
				glm::vec3					 BoundingBoxMax;
				glm::vec3				     Center;
				unsigned int				 CollisionSurface;
				std::vector<OctTreeSurface*> Links;

			public:

				// ---------------------------------------------------------------
				// public data

				unsigned int				 IntersectionFlag;
				bool						 Visited;

				// ---------------------------------------------------------------
				// getters

				int				 GetId() const { return Id; }
				int				 GetI1() const { return I1; }
				int				 GetI2() const { return I2; }
				int				 GetI3() const { return I3; }
				const glm::vec3 &GetCenter() const { return Center; }
				const float		 GetArea() const { return Area; }
				const glm::vec3 &GetNormal() const { return Normal; }
				const glm::vec3 &GetBoundingBoxMin() const { return BoundingBoxMin; }
				const glm::vec3 &GetBoundingBoxMax() const { return BoundingBoxMax; }
				unsigned int	GetCollisionFlag() const { return CollisionSurface; }
				const std::vector<OctTreeSurface*> &GetLinks() const { return Links; }

				// ---------------------------------------------------------------
				// setters

				void SetI1(int i1) { I1 = i1; }
				void SetI2(int i2) { I2 = i2; }
				void SetI3(int i3) { I3 = i3; }
				void SetCenter(const glm::vec3& center)	{ Center = center; }

				void AddTriangleLink(OctTreeSurface *tri) 
				{
					Links.emplace_back(tri); 
				}
				
				void ClearLinks() 
				{
					Links.clear(); 
				}

				void ComputeMetrics(const glm::vec3 &p0,const glm::vec3 &p1,const glm::vec3 &p2)
				{
					Center = (p0 + p1 + p2) / 3.0f;

					BoundingBoxMin.x = p0.x;
					BoundingBoxMin.y = p0.y;
					BoundingBoxMin.z = p0.z;

					if (p1.x < BoundingBoxMin.x) BoundingBoxMin.x = p1.x;
					if (p2.x < BoundingBoxMin.x) BoundingBoxMin.x = p2.x;
					if (p1.y < BoundingBoxMin.y) BoundingBoxMin.y = p1.y;
					if (p2.y < BoundingBoxMin.y) BoundingBoxMin.y = p2.y;
					if (p1.z < BoundingBoxMin.z) BoundingBoxMin.z = p1.z;
					if (p2.z < BoundingBoxMin.z) BoundingBoxMin.z = p2.z;

					BoundingBoxMax.x = p0.x;
					BoundingBoxMax.y = p0.y;
					BoundingBoxMax.z = p0.z;

					if (p1.x > BoundingBoxMax.x) BoundingBoxMax.x = p1.x;
					if (p2.x > BoundingBoxMax.x) BoundingBoxMax.x = p2.x;
					if (p1.y > BoundingBoxMax.y) BoundingBoxMax.y = p1.y;
					if (p2.y > BoundingBoxMax.y) BoundingBoxMax.y = p2.y;
					if (p1.z > BoundingBoxMax.z) BoundingBoxMax.z = p1.z;
					if (p2.z > BoundingBoxMax.z) BoundingBoxMax.z = p2.z;

					Normal = glm::normalize(glm::cross(p1 - p0, p2 - p0));

					glm::vec3 u = p1 - p0;
					glm::vec3 v = p2 - p0;
					glm::vec3 p = glm::cross(u, v);
					Area = fabs(0.5f *(sqrtf(p.x*p.x + p.y*p.y + p.z*p.z)));

				}

				// ---------------------------------------------------------------
				// ctor / dtor

				OctTreeSurface(const int id, 
					           const int i1, const int i2, const int i3, 
							   const glm::vec3 &p0,
							   const glm::vec3 &p1,
							   const glm::vec3 &p2,
					           const unsigned int coolisionsurface)
				{

					IntersectionFlag = 0;
					CollisionSurface = coolisionsurface;
					Visited			 = false;

					Id = id;

					I1 = i1;
					I2 = i2;
					I3 = i3;

					ComputeMetrics(p0,p1,p2);
				}

				~OctTreeSurface()
				{}

		};


	}
}